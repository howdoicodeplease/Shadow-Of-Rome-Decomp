#ifndef RECOVERED_CTRL34_CTRL34_INIT_CPP
#define RECOVERED_CTRL34_CTRL34_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl34.cpp: ctrl34_init at 0x3e9450, 16 bytes, linkage ctrl34_init__FP9classCTRL, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 20) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl34_init(classCTRL* p0)
{
    p0->mRno0 = ((unsigned int)(p0->mRno0) + 1);
}

#endif
