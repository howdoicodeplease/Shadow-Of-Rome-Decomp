#ifndef RECOVERED_CTRL28_CTRL28_MOVE_CPP
#define RECOVERED_CTRL28_CTRL28_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from ctrl28.cpp: ctrl28_move at 0x3beda0, 24 bytes, linkage ctrl28_move__FP9classCTRL, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl28_move(classCTRL* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
