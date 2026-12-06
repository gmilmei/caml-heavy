/* Count free-list consumption between collections. State lives in a Lisp
 * string, so checkpointing preserves it without saving C-library globals. */
#include "lelispc.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern Ptr GIfreelm, GIfreelu;

struct ConsState {
    uint64_t total, available;
    uint32_t magic, flags;
};
#define CONS_MAGIC UINT32_C(0x434f4e53)
#define CONS_ACTIVE 1u
#define CONS_COLLECTING 2u
#define CONS_INVALID 4u
_Static_assert(sizeof(struct ConsState) == 24, "Lisp counter state ABI");

static unsigned char *state_bytes(Ptr object) {
    if (object < GIbstrg || object >= GIbsymb ||
            (uintptr_t)(object->Val + 1)->Val != sizeof(struct ConsState)) return NULL;
    return (unsigned char *)(object->Val + 2);
}

static int free_count(uint64_t *count) {
    uintptr_t first = (uintptr_t)GIbcons, last = (uintptr_t)GIecons;
    uint64_t capacity = (last - first) / (2 * sizeof(*GIfcons));
    Ptr current = GIfcons;
    *count = 0;
    while (current != GInil) {
        uintptr_t address = (uintptr_t)current;
        if (address < first || address >= last ||
                (address - first) % (2 * sizeof(*current)) || ++*count > capacity) return 0;
        current = (current + 1)->Val;
    }
    return 1;
}

static int sample(struct ConsState *state) {
    uint64_t remaining;
    if (!free_count(&remaining)) goto invalid;
    if (state->magic != CONS_MAGIC || !(state->flags & CONS_ACTIVE)) {
        *state = (struct ConsState){0, remaining, CONS_MAGIC, CONS_ACTIVE};
        return 1;
    }
    if (state->flags & (CONS_INVALID | CONS_COLLECTING)) goto invalid;
    /* FREECONS/FREETREE are outside Caml's GC-managed allocation protocol. */
    if (remaining > state->available || UINT64_MAX - state->total < state->available - remaining)
        goto invalid;
    state->total += state->available - remaining;
    state->available = remaining;
    return 1;
invalid:
    state->flags |= CONS_INVALID;
    return 0;
}

const char *caml_cons_count(Ptr object) {
    static char result[32];
    unsigned char *bytes = state_bytes(object);
    struct ConsState state;
    if (!bytes) return "";
    memcpy(&state, bytes, sizeof(state));
    int valid = sample(&state);
    memcpy(bytes, &state, sizeof(state));
    if (!valid) return "";
    snprintf(result, sizeof(result), "%" PRIu64, state.total);
    return result;
}

int caml_cons_before_gc(Ptr object) {
    unsigned char *bytes = state_bytes(object);
    struct ConsState state;
    if (!bytes) return 0;
    memcpy(&state, bytes, sizeof(state));
    if (state.magic != CONS_MAGIC || !(state.flags & CONS_ACTIVE)) return 1;
    int valid = sample(&state);
    state.flags |= CONS_COLLECTING;
    memcpy(bytes, &state, sizeof(state));
    return valid;
}

int caml_cons_after_gc(Ptr object) {
    unsigned char *bytes = state_bytes(object);
    struct ConsState state;
    if (!bytes) return 0;
    memcpy(&state, bytes, sizeof(state));
    if (state.magic != CONS_MAGIC || !(state.flags & CONS_ACTIVE)) return 1;
    if (!(state.flags & CONS_COLLECTING)) state.flags |= CONS_INVALID;
    state.flags &= ~CONS_COLLECTING;
    /* These are the free counts at the end of sweep, before Lisp callbacks
     * can allocate again. Include callback allocations in the next sample. */
    state.available = (uint64_t)(uintptr_t)GIfreelm * 1024 + (uintptr_t)GIfreelu;
    memcpy(bytes, &state, sizeof(state));
    return !(state.flags & CONS_INVALID);
}
