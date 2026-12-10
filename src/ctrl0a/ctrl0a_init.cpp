#ifndef RECOVERED_CTRL0A_CTRL0A_INIT_CPP
#define RECOVERED_CTRL0A_CTRL0A_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl0a.cpp: ctrl0a_init at 0x328460, 24 bytes, linkage ctrl0a_init__FP9classCTRL, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl0a_init(classCTRL* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
