#ifndef RECOVERED_CTRL33_CTRL33_INIT_CPP
#define RECOVERED_CTRL33_CTRL33_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl33.cpp: ctrl33_init at 0x3e88e0, 16 bytes, linkage ctrl33_init__FP9classCTRL, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 20) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl33_init(classCTRL* p0)
{
    p0->mRno0 = ((unsigned int)(p0->mRno0) + 1);
}

#endif
