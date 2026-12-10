#ifndef RECOVERED_C_SALVO_CHECK_DECIUS_NAIL_COUNTER_UP_CPP
#define RECOVERED_C_SALVO_CHECK_DECIUS_NAIL_COUNTER_UP_CPP

#include "include/recovered_types.h"

// Recovered from c_salvo_check.cpp: decius_nail_counter_up at 0x3af540, 32 bytes, linkage decius_nail_counter_up__16classSALVO_CHECKFv, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1836) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSALVO_CHECK,
// resolved through its base-class chain.

unsigned int classSALVO_CHECK::decius_nail_counter_up()
{
    if ((mDecius_nail_counter < 255)) {
        mDecius_nail_counter = ((unsigned int)(mDecius_nail_counter) + 1);
    }
    return (unsigned int)(mDecius_nail_counter);
}

#endif
