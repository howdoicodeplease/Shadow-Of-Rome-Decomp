#ifndef RECOVERED_CTRL01_CTRL01_INIT_CPP
#define RECOVERED_CTRL01_CTRL01_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl01.cpp: ctrl01_init at 0x29f810, 24 bytes, linkage ctrl01_init__FP9classCTRL, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl01_init(classCTRL* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
