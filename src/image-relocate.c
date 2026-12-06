/* Local saved-image support for Caml closures on the installed GELL runtime.
 * No interpreter files are changed. All Lisp addresses stay owned by Le-Lisp.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lelispc.h"

extern Ptr GIbheap, GIcheap, GIestack;

static char *text(Ptr value) {
    return (char *)(value->Val + 2);
}
static Ptr car(Ptr value) { return value->Val; }
static Ptr cdr(Ptr value) { return (value + 1)->Val; }

/* Each record is (descriptor timestamp 24-byte-string). Match in loader order,
 * since the cache can instantiate the same descriptor more than once. */
struct capture { Ptr next; int failed; size_t count; };
static int capture_module(struct dl_phdr_info *info, size_t size, void *argument) {
    struct capture *capture = argument;
    const char *base = strrchr(info->dlpi_name, '/');
    struct GellModule *module;
    void *handle;
    Ptr record;
    uintptr_t values[3] = { info->dlpi_addr, 0, 0 };
    unsigned int i;
    int private_copy = base && !strncmp(base + 1, "lelisp-load.", 12);
    (void)size;
    if (!*info->dlpi_name) return 0;
    if (capture->next == GInil) {
        if (private_copy) capture->failed = 1;
        return capture->failed;
    }
    record = car(capture->next);
    handle = dlopen(info->dlpi_name, RTLD_NOLOAD | RTLD_LAZY);
    module = handle ? dlsym(handle, text(car(record))) : NULL;
    /* Snapshotting changes saved filenames without remapping live modules.
     * Match direct instances by descriptor in loader order, not by saved path.
     * Support libraries do not export the expected GELL descriptor. */
    if (!module && !private_copy) {
        if (handle) dlclose(handle);
        return 0;
    }
    if (!module || module->gellmodulestamp != GELLMODULESTAMP ||
        strcmp(module->timestamp, text(car(cdr(record))))) {
        if (handle) dlclose(handle);
        capture->failed = 1;
        return 1;
    }
    for (i = 0; i < info->dlpi_phnum; ++i) {
        const ElfW(Phdr) *phdr = &info->dlpi_phdr[i];
        if (phdr->p_type == PT_LOAD && (phdr->p_flags & PF_X)) {
            if (values[1]) { capture->failed = 1; break; }
            values[1] = info->dlpi_addr + phdr->p_vaddr;
            values[2] = values[1] + phdr->p_memsz;
        }
    }
    dlclose(handle);
    if (!values[1] || capture->failed) { capture->failed = 1; return 1; }
    memcpy(text(car(cdr(cdr(record)))), values, sizeof(values));
    capture->next = cdr(capture->next);
    ++capture->count;
    return 0;
}

struct code_segment { uintptr_t base, start, end; int failed; };
static int find_code_segment(struct dl_phdr_info *info, size_t size, void *argument) {
    struct code_segment *segment = argument;
    (void)size;
    if (info->dlpi_addr != segment->base) return 0;
    for (unsigned int i = 0; i < info->dlpi_phnum; ++i) {
        const ElfW(Phdr) *header = &info->dlpi_phdr[i];
        if (header->p_type == PT_LOAD && (header->p_flags & PF_X)) {
            if (segment->start) { segment->failed = 1; return 1; }
            segment->start = info->dlpi_addr + header->p_vaddr;
            segment->end = segment->start + header->p_memsz;
        }
    }
    return 1;
}
int caml_image_capture(Ptr records) {
    struct GellModule *(*descriptor)(int) = dlsym(RTLD_DEFAULT, "caml_session_module_descriptor");
    if (records != GInil && descriptor && descriptor((int)(uintptr_t)car(cdr(cdr(cdr(car(records))))))) {
        for (Ptr cursor = records; cursor != GInil; cursor = cdr(cursor)) {
            Ptr record = car(cursor);
            struct GellModule *module = descriptor((int)(uintptr_t)car(cdr(cdr(cdr(record)))));
            Dl_info info;
            struct code_segment segment = {0};
            uintptr_t values[3];
            if (!module || strcmp(module->timestamp, text(car(cdr(record)))) || !dladdr(module, &info)) return 0;
            segment.base = (uintptr_t)info.dli_fbase;
            dl_iterate_phdr(find_code_segment, &segment);
            if (segment.failed || !segment.start || segment.end <= segment.start) return 0;
            values[0] = segment.base; values[1] = segment.start; values[2] = segment.end;
            memcpy(text(car(cdr(cdr(record)))), values, sizeof(values));
        }
        return 1;
    }
    struct capture capture = { records, 0, 0 };
    dl_iterate_phdr(capture_module, &capture);
    return !capture.failed && capture.next == GInil;
}

struct mapping { uintptr_t start, end, old_base, new_base; };
static int compare_mapping(const void *left, const void *right) {
    const struct mapping *a = left, *b = right;
    return (a->start > b->start) - (a->start < b->start);
}
static void relocate(Ptr *slot, const struct mapping *maps, size_t count) {
    uintptr_t value = (uintptr_t)*slot;
    size_t low = 0, high = count;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (value < maps[mid].start) high = mid;
        else if (value >= maps[mid].end) low = mid + 1;
        else {
            *slot = (Ptr)(value - maps[mid].old_base + maps[mid].new_base);
            return;
        }
    }
}

int caml_image_relocate(Ptr old_records, Ptr new_records) {
    Ptr cursor, object;
    size_t count = 0, i;
    struct mapping *maps;
    for (cursor = old_records; cursor != GInil; cursor = cdr(cursor)) ++count;
    maps = calloc(count, sizeof(*maps));
    if (!maps) return 0;
    for (i = 0; i < count; ++i) {
        uintptr_t old[3], fresh[3];
        if (new_records == GInil) { free(maps); return 0; }
        memcpy(old, text(car(cdr(cdr(car(old_records))))), sizeof(old));
        memcpy(fresh, text(car(cdr(cdr(car(new_records))))), sizeof(fresh));
        if (old[2] - old[1] != fresh[2] - fresh[1] || old[1] >= old[2]) {
            free(maps); return 0;
        }
        maps[i] = (struct mapping){old[1], old[2], old[0], fresh[0]};
        old_records = cdr(old_records);
        new_records = cdr(new_records);
    }
    if (new_records != GInil) { free(maps); return 0; }
    qsort(maps, count, sizeof(*maps), compare_mapping);
    {
        size_t used = 0;
        for (i = 0; i < count; ++i) {
            if (used && maps[used-1].start == maps[i].start && maps[used-1].end == maps[i].end &&
                maps[used-1].old_base == maps[i].old_base && maps[used-1].new_base == maps[i].new_base) continue;
            if (used && maps[used-1].end > maps[i].start) { free(maps); return 0; }
            maps[used++] = maps[i];
        }
        count = used;
    }

    /* Visit each pointer slot exactly once, even if old and new code ranges
     * overlap. Never scan string/bignum bytes or floating-point payloads. */
    for (object = GIbsymb; object < GIecons; ++object)
        relocate(&object->Val, maps, count);
    for (object = GIbvect; object < GIbstrg; object += 2) {
        Ptr storage = object->Val;
        uintptr_t length;
        relocate(&(object + 1)->Val, maps, count);
        if (storage < GIbheap || storage + 2 > GIcheap) continue;
        if (storage->Val != object) { free(maps); return 0; }
        length = (uintptr_t)(storage + 1)->Val;
        if (length > (uintptr_t)(GIcheap - storage - 2)) { free(maps); return 0; }
        for (i = 0; i < length; ++i) relocate(&(storage + 2 + i)->Val, maps, count);
    }
    for (object = GIsp; object < GIestack; ++object)
        relocate(&object->Val, maps, count);
    relocate(&GIa1, maps, count);
    relocate(&GIa2, maps, count);
    relocate(&GIa3, maps, count);
    relocate(&GIa4, maps, count);
    free(maps);
    return 1;
}
