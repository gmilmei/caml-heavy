/* Change the active input string; INCHAN saves it in the channel record. */
#include "lelispc.h"
extern Ptr GIligne;

Ptr caml_set_input_buffer(Ptr buffer) {
    GIligne = buffer;
    return buffer;
}
