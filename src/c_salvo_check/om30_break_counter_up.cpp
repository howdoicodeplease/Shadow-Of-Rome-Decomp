#ifndef RECOVERED_C_SALVO_CHECK_OM30_BREAK_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_OM30_BREAK_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: om30_break_counter_up at 0x3af560, 32 bytes, linkage om30_break_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1833) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::om30_break_counter_up()
{
    if ((mOm30_break_counter < 255)) {
        mOm30_break_counter = ((unsigned int)(mOm30_break_counter) + 1);
    }
    return (unsigned int)(mOm30_break_counter);
}

#endif
