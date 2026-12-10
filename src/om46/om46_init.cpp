#ifndef RECOVERED_OM46_OM46_INIT_CPP
#define RECOVERED_OM46_OM46_INIT_CPP

#include "include/recovered_types.h"

// Recovered from om46.cpp: om46_init at 0x313a40, 36 bytes, linkage om46_init__FP7classOM, return void.
//
// Retail code: 7 store(s) through the object or
// a derived base (sb 20; sb 21; sb 22; sb 23; sh 624; sh 772; sb 27) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void om46_init(classOM* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
    p0->mTimer0 = 0;
    p0->mWeight = 0;
    p0->mFree3 = 1;
}

#endif
