#ifndef RECOVERED_OMC4_OMC4_DIE_CPP
#define RECOVERED_OMC4_OMC4_DIE_CPP

#include "include/recovered_types.h"

// Recovered from omc4.cpp: omc4_die at 0x3eb5d0, 28 bytes, linkage omc4_die__FP7classOM, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void omc4_die(classOM* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
