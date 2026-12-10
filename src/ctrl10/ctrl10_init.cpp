#ifndef RECOVERED_CTRL10_CTRL10_INIT_CPP
#define RECOVERED_CTRL10_CTRL10_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl10.cpp: ctrl10_init at 0x3349f0, 36 bytes, linkage ctrl10_init__FP9classCTRL, return void.
//
// Retail code: 7 store(s) through the object or
// a derived base (sw 944; sw 948; sw 952; sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl10_init(classCTRL* p0)
{
    p0->mFree[0] = 0;
    p0->mFree[1] = 0;
    p0->mFree[2] = 0;
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
