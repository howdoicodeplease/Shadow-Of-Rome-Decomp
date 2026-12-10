#ifndef RECOVERED_OM80_OM80_DIE_CPP
#define RECOVERED_OM80_OM80_DIE_CPP

#include "include/recovered_types.h"

// Recovered from om80.cpp: om80_die at 0x299c20, 24 bytes, linkage om80_die__FP7classOM, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void om80_die(classOM* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
