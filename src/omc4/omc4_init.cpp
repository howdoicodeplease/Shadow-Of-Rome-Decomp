#ifndef RECOVERED_OMC4_OMC4_INIT_CPP
#define RECOVERED_OMC4_OMC4_INIT_CPP

#include "include/recovered_types.h"

// Recovered from omc4.cpp: omc4_init at 0x3eb720, 40 bytes, linkage omc4_init__FP7classOM, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23; sb 1941; sh 772) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void omc4_init(classOM* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
    p0->mOm_free[21] = 128;
    p0->mWeight = 5;
}

#endif
