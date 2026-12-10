#ifndef RECOVERED_C_SALVO_CHECK_THROW_IN_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_THROW_IN_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: throw_in_counter_up at 0x3af580, 32 bytes, linkage throw_in_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1832) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::throw_in_counter_up()
{
    if ((mThrow_in_counter < 255)) {
        mThrow_in_counter = ((unsigned int)(mThrow_in_counter) + 1);
    }
    return (unsigned int)(mThrow_in_counter);
}

#endif
