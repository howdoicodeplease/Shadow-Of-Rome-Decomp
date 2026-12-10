#ifndef RECOVERED_C_MOTION_BASE_PREPARE_CPP
#define RECOVERED_C_MOTION_BASE_PREPARE_CPP

#include "include/recovered_types.h"

// Recovered from c_motion_base.cpp: prepare at 0x23af90, 20 bytes, linkage prepare__16classMOTION_BASEFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 152) ending in jr ra.
// Member names come from the DWARF record for classMOTION_BASE,
// resolved through its base-class chain.

void classMOTION_BASE::prepare()
{
    mAttribute = (mAttribute & -9);
}

#endif
