#ifndef RECOVERED_CTRL36_CTRL36_INIT_CPP
#define RECOVERED_CTRL36_CTRL36_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl36.cpp: ctrl36_init at 0x3f0860, 64 bytes, linkage ctrl36_init__FP9classCTRL, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sb 20; sb 21; sb 24; sb 26; sw 944; sb 20) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl36_init(classCTRL* p0)
{
    p0->mRno0 = 1;
    p0->mRno1 = 0;
    p0->mFree0 = 0;
    p0->mFree2 = 0;
    p0->mFree[0] = -1;
    if ((*(unsigned short*)((char *)0x4BE2E8 + 0) == *(unsigned short*)((char *)0x4BE2F2 + 0))) {
        p0->mRno0 = 2;
    }
}

#endif
