#ifndef RECOVERED_OM01_OM01_FREE_CPP
#define RECOVERED_OM01_OM01_FREE_CPP

#include "include/recovered_types.h"

// Recovered from om01.cpp: om01_free at 0x1b2260, 28 bytes, linkage om01_free__FP7classOM, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void om01_free(classOM* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
