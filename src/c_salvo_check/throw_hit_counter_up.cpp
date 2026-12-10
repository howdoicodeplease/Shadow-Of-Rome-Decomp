#ifndef RECOVERED_C_SALVO_CHECK_THROW_HIT_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_THROW_HIT_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: throw_hit_counter_up at 0x3af5a0, 32 bytes, linkage throw_hit_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1825) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::throw_hit_counter_up()
{
    if ((mThrow_hit_counter < 255)) {
        mThrow_hit_counter = ((unsigned int)(mThrow_hit_counter) + 1);
    }
    return (unsigned int)(mThrow_hit_counter);
}

#endif
