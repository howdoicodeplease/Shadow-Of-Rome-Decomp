#ifndef RECOVERED_CTRL0B_CTRL0B_MOVE_INIT_CPP
#define RECOVERED_CTRL0B_CTRL0B_MOVE_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl0b.cpp: ctrl0b_move_init at 0x3290e0, 20 bytes, linkage ctrl0b_move_init__FP9classCTRL, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl0b_move_init(classCTRL* p0)
{
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
