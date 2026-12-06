/* No Lisp evaluation between the two observations: each requested CONS must
 * contribute exactly one, including cells that become garbage immediately. */
#include "lelispc.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

extern const char *caml_cons_count(Ptr state);
extern void llm3_simple_call(Ptr (*function)(void));
extern Ptr GXfrcons(void), GXfrtree(void);

/* Use the real kernel deallocators, with no intervening Lisp allocations
 * between the baseline, explicit release and next observation. */
const char *caml_cons_deallocate_probe(Ptr state, Fix tree) {
    Ptr saved[4] = {GIa1, GIa2, GIa3, GIa4};
    GIa1 = GInil;
    for (unsigned i = 0; i < (tree ? 32u : 1u); ++i)
        GIa1 = llrt_cons(GInil, GIa1);
    const char *result;
    if (!*caml_cons_count(state)) {
        result = "counter already invalid";
    } else {
        llm3_simple_call(tree ? GXfrtree : GXfrcons);
        GIa1 = GInil; /* No root may retain a cell just returned to the list. */
        result = *caml_cons_count(state) ? "explicit release was not detected" : "invalidated";
    }
    GIa1 = saved[0]; GIa2 = saved[1]; GIa3 = saved[2]; GIa4 = saved[3];
    return result;
}

const char *caml_cons_probe(Ptr state, Fix count) {
    static char result[32];
    const char *text = caml_cons_count(state);
    if (!*text || count < 0) return "";
    uint64_t before = strtoull(text, NULL, 10);
    while (count-- > 0) (void)llrt_cons(GInil, GInil);
    text = caml_cons_count(state);
    if (!*text) return "";
    uint64_t after = strtoull(text, NULL, 10);
    snprintf(result, sizeof(result), "%" PRIu64, after - before);
    return result;
}

const char *caml_cons_exhaust_probe(Ptr state) {
    const char *text = caml_cons_count(state);
    if (!*text) return "invalid before collection";
    uint64_t before = strtoull(text, NULL, 10), allocations = 0;
    while (GIfcons != GInil) {
        (void)llrt_cons(GInil, GInil);
        ++allocations;
    }
    /* This allocation must run the collector from an empty free list. */
    (void)llrt_cons(GInil, GInil);
    ++allocations;
    text = caml_cons_count(state);
    if (!*text) return "invalid after collection";
    uint64_t after = strtoull(text, NULL, 10);
    /* With this test image the GC callbacks allocate no Cons cells. */
    if (after >= before && after - before == allocations) return "ok";
    static char result[96];
    snprintf(result, sizeof(result), "observed=%" PRIu64 " issued=%" PRIu64,
             after - before, allocations);
    return result;
}

const char *caml_cons_native_probe(Ptr state, Ptr function, Fix count) {
    static char result[32];
    const char *text = caml_cons_count(state);
    if (!*text || (uintptr_t)(function + 6)->Val != 2) return "bad native probe";
    uint64_t before = strtoull(text, NULL, 10);
    Ptr saved[4] = {GIa1, GIa2, GIa3, GIa4};
    GIa1 = LL_FIX(count);
    llm3_simple_call((Ptr (*)(void))(uintptr_t)(function + 2)->Val);
    GIa1 = saved[0]; GIa2 = saved[1]; GIa3 = saved[2]; GIa4 = saved[3];
    text = caml_cons_count(state);
    if (!*text) return "";
    uint64_t after = strtoull(text, NULL, 10);
    snprintf(result, sizeof(result), "%" PRIu64, after - before);
    return result;
}
