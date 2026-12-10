#ifndef RECOVERED_C_SALVO_CHECK_CHOP_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_CHOP_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: chop_counter_up at 0x3af600, 32 bytes, linkage chop_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1821) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::chop_counter_up()
{
    if ((mChop_counter < 255)) {
        mChop_counter = ((unsigned int)(mChop_counter) + 1);
    }
    return (unsigned int)(mChop_counter);
}

#endif
