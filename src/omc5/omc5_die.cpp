#ifndef RECOVERED_OMC5_OMC5_DIE_CPP
#define RECOVERED_OMC5_OMC5_DIE_CPP

#include "include/recovered_types.h"

// Recovered from omc5.cpp: omc5_die at 0x3f3b40, 24 bytes, linkage omc5_die__FP7classOM, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void omc5_die(classOM* p0)
{
    p0->mRno0 = 2;
    p0->mRno1 = 0;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
