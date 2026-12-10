#ifndef RECOVERED_C_SALVO_CHECK_BIRD_KILL_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_BIRD_KILL_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: bird_kill_counter_up at 0x3af520, 32 bytes, linkage bird_kill_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1837) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::bird_kill_counter_up()
{
    if ((mBird_kill_counter < 255)) {
        mBird_kill_counter = ((unsigned int)(mBird_kill_counter) + 1);
    }
    return (unsigned int)(mBird_kill_counter);
}

#endif
