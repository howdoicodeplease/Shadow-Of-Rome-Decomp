#ifndef RECOVERED_CTRL0D_CTRL0D_INIT_CPP
#define RECOVERED_CTRL0D_CTRL0D_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl0d.cpp: ctrl0d_init at 0x329b50, 28 bytes, linkage ctrl0d_init__FP9classCTRL, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23; sw 944) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl0d_init(classCTRL* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
    p0->mFree[0] = 0;
}

#endif
