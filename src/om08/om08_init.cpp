#ifndef RECOVERED_OM08_OM08_INIT_CPP
#define RECOVERED_OM08_OM08_INIT_CPP

#include "include/recovered_types.h"

// Recovered from om08.cpp: om08_init at 0x212e60, 28 bytes, linkage om08_init__FP7classOM, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23; sh 624) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void om08_init(classOM* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
    p0->mTimer0 = 0;
}

#endif
