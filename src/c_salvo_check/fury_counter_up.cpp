#ifndef RECOVERED_C_SALVO_CHECK_FURY_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_FURY_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: fury_counter_up at 0x3af5c0, 32 bytes, linkage fury_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1824) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::fury_counter_up()
{
    if ((mFury_counter < 255)) {
        mFury_counter = ((unsigned int)(mFury_counter) + 1);
    }
    return (unsigned int)(mFury_counter);
}

#endif
