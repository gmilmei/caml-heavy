/* Aggregate arguments use temporary C storage. Never expose a movable Lisp
 * vector payload, or temporarily replace Lisp elements with native doubles. */
#define _GNU_SOURCE
#include "lelispc.h"
#include <dlfcn.h>
#include <limits.h>
#include <ffi.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern void llm3_simple_call(Ptr (*function)(void));
extern Ptr llrt_loc64(Ptr value);

const char *caml_foreign_origin(void *address) {
    Dl_info information;
    static char canonical[PATH_MAX];
    if (!dladdr(address, &information) || !information.dli_fname) return "";
    return realpath(information.dli_fname, canonical) ? canonical : information.dli_fname;
}

static Ptr string_value(const char *text) {
    GIa1 = (Ptr)(uintptr_t)strlen(text);
    GIa2 = (Ptr)text;
    llm3_simple_call(GXcrastrg);
    return GIa1;
}

static int address_value(Ptr value, uintptr_t *out) {
    if ((uintptr_t)value <= UINT16_MAX) { *out = (uintptr_t)value; return 1; }
    if (value >= GIbcons && value < GIecons) {
        if ((uintptr_t)value->Val > UINT16_MAX ||
            (uintptr_t)(value + 1)->Val > UINT16_MAX) return 0;
        *out = ((uintptr_t)value->Val << 16) | (uintptr_t)(value + 1)->Val;
        return 1;
    }
    if (value >= GIbvect && value < GIbstrg &&
        (uintptr_t)(value->Val + 1)->Val == 4) {
        *out = 0;
        for (unsigned j = 0; j < 4; ++j) {
            uintptr_t part = (uintptr_t)(value->Val + 2 + j)->Val;
            if (part > UINT16_MAX) return 0;
            *out |= part << (16 * j);
        }
        return 1;
    }
    return 0;
}

Ptr caml_foreign_dispatch(Ptr call) {
    /* Descriptor: #[encoded-address return-code argument-code-vector].
     * CALL and the original tuple stay rooted by the outer CALLEXTERN frame.
     * Heap object headers stay put; reacquire payloads after every GC. */
    Ptr descriptor = call->Val, tuple = (call + 1)->Val;
    Ptr codes = (descriptor->Val + 4)->Val;
    unsigned count = (uintptr_t)(codes->Val + 1)->Val;
    int result_code = (uintptr_t)(descriptor->Val + 3)->Val;
    uintptr_t target;
    const char *error = NULL;
    union value { long integer; double real; void *pointer; } inputs[16], output;
    ffi_type *types[16], *return_type;
    void *values[16], *buffers[16] = {0};
    Ptr objects[16];
    unsigned kinds[16], owners[16];
    int indirect_int[16];
    double indirect_float[16];
    ffi_cif cif;
    unsigned initialized = 0;
    if (count > 16 || !address_value((descriptor->Val + 2)->Val, &target)) {
        error = "Invalid foreign call descriptor"; goto done;
    }
    for (unsigned i = 0; i < count; ++i) {
        Ptr object = i + 1 < count ? tuple->Val : tuple;
        if (i + 1 < count) tuple = (tuple + 1)->Val;
        unsigned kind = (uintptr_t)(codes->Val + 2 + i)->Val;
        objects[i] = object; kinds[i] = kind; owners[i] = i;
        initialized = i + 1;
        values[i] = &inputs[i]; types[i] = &ffi_type_pointer;
        switch (kind) {
        case 0: inputs[i].pointer = object; break;
        case 1: types[i] = &ffi_type_slong; inputs[i].integer = (Fix)(uintptr_t)object; break;
        case 2: types[i] = &ffi_type_double; inputs[i].real = Lfloat_to_Cfloat(object); break;
        case 3: {
            for (unsigned j = 0; j < i; ++j)
                if (kinds[j] == 3 && objects[j] == object) { owners[i] = owners[j]; break; }
            if (owners[i] != i) { inputs[i].pointer = buffers[owners[i]]; break; }
            size_t length = (uintptr_t)(object->Val + 1)->Val;
            buffers[i] = malloc(length + 1);
            if (!buffers[i]) { error = "Cannot allocate foreign string buffer"; goto done; }
            memcpy(buffers[i], object->Val + 2, length);
            ((char *)buffers[i])[length] = 0;
            inputs[i].pointer = buffers[i];
            break;
        }
        case 5:
            indirect_int[i] = (Fix)(uintptr_t)object;
            inputs[i].pointer = &indirect_int[i]; break;
        case 6:
            indirect_float[i] = Lfloat_to_Cfloat(object);
            inputs[i].pointer = &indirect_float[i]; break;
        case 4: case 7: case 8: {
            if (object < GIbvect || object >= GIbstrg) {
                error = "Expected a vector for a foreign array argument"; goto done;
            }
            for (unsigned j = 0; j < i; ++j) {
                if (objects[j] == object && (kinds[j] == 4 || kinds[j] == 7 || kinds[j] == 8)) {
                    if (kinds[j] != kind) {
                        error = "Same vector passed with different C element types"; goto done;
                    }
                    owners[i] = owners[j]; break;
                }
            }
            if (owners[i] != i) { inputs[i].pointer = buffers[owners[i]]; break; }
            size_t length = (uintptr_t)(object->Val + 1)->Val;
            size_t width = kind == 7 ? sizeof(int) : kind == 8 ? sizeof(double) : sizeof(Ptr);
            if (length > SIZE_MAX / width) { error = "Foreign array is too large"; goto done; }
            buffers[i] = calloc(length ? length : 1, width);
            if (!buffers[i]) { error = "Cannot allocate foreign array buffer"; goto done; }
            for (size_t j = 0; j < length; ++j) {
                Ptr element = (object->Val + 2 + j)->Val;
                if (kind == 7) ((int *)buffers[i])[j] = (Fix)(uintptr_t)element;
                else if (kind == 8) ((double *)buffers[i])[j] = Lfloat_to_Cfloat(element);
                else ((Ptr *)buffers[i])[j] = element;
            }
            inputs[i].pointer = buffers[i];
            break;
        }
        case 10: {
            uintptr_t address;
            if (!address_value(object, &address)) { error = "Invalid foreign address argument"; goto done; }
            inputs[i].pointer = (void *)address; break;
        }
        default: error = "Unsupported foreign argument type"; goto done;
        }
    }
    return_type = result_code == 1 ? &ffi_type_slong :
                  result_code == 2 ? &ffi_type_double :
                  result_code == 11 ? &ffi_type_void : &ffi_type_pointer;
    if (ffi_prep_cif(&cif, FFI_DEFAULT_ABI, count, return_type, types) != FFI_OK) {
        error = "Cannot prepare foreign C signature"; goto done;
    }
    GIa1 = GInil;
    ffi_call(&cif, FFI_FN(target), &output, values);
    switch (result_code) {
    case 1: GIa1 = LL_FIX(output.integer); break;
    case 2: GIa1 = Cfloat_to_Lfloat(output.real); break;
    case 3: GIa1 = output.pointer ? string_value(output.pointer) : GInil; break;
    case 10: GIa1 = llrt_loc64(output.pointer); break;
    case 11: GIa1 = GInil; break;
    default: GIa1 = output.pointer; break;
    }
    /* Float copyback can collect: retain the result on the Lisp stack. */
    (--GIsp)->Val = GIa1;
    for (unsigned i = 0; i < count; ++i) {
        if (!buffers[i]) continue;
        Ptr object = objects[i];
        size_t length = (uintptr_t)(object->Val + 1)->Val;
        if (kinds[i] == 3) memcpy(object->Val + 2, buffers[i], length);
        else for (size_t j = 0; j < length; ++j) {
            Ptr value;
            if (kinds[i] == 7) value = LL_FIX(((int *)buffers[i])[j]);
            else if (kinds[i] == 8) value = Cfloat_to_Lfloat(((double *)buffers[i])[j]);
            else value = ((Ptr *)buffers[i])[j];
            (object->Val + 2 + j)->Val = value;
        }
    }
    GIa1 = (GIsp++)->Val;
done:
    for (unsigned i = 0; i < initialized; ++i) free(buffers[i]);
    if (error) { GIa1 = string_value(error); return llrt_cons((Ptr)1, GIa1); }
    return llrt_cons(GInil, GIa1);
}
