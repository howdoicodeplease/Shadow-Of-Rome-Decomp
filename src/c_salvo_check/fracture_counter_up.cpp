#ifndef RECOVERED_C_SALVO_CHECK_FRACTURE_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_FRACTURE_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: fracture_counter_up at 0x3af5e0, 32 bytes, linkage fracture_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1822) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::fracture_counter_up()
{
    if ((mFracture_counter < 255)) {
        mFracture_counter = ((unsigned int)(mFracture_counter) + 1);
    }
    return (unsigned int)(mFracture_counter);
}

#endif
