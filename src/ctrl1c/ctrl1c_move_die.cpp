#ifndef RECOVERED_CTRL1C_CTRL1C_MOVE_DIE_CPP
#define RECOVERED_CTRL1C_CTRL1C_MOVE_DIE_CPP

#include "include/recovered_types.h"

// Recovered from ctrl1c.cpp: ctrl1c_move_die at 0x38a970, 24 bytes, linkage ctrl1c_move_die__FP9classCTRL, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl1c_move_die(classCTRL* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
