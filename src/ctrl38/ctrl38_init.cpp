#ifndef RECOVERED_CTRL38_CTRL38_INIT_CPP
#define RECOVERED_CTRL38_CTRL38_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl38.cpp: ctrl38_init at 0x3f7650, 20 bytes, linkage ctrl38_init__FP9classCTRL, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 20; sb 21; sb 24) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl38_init(classCTRL* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mFree0 = 0;
}

#endif
