#ifndef RECOVERED_EM44_EM44_CHECK_NORMAL_CPP
#define RECOVERED_EM44_EM44_CHECK_NORMAL_CPP

#include "include/recovered_types.h"

// Recovered from em44.cpp: em44_check_normal at 0x29fb20, 40 bytes, linkage em44_check_normal__FP13classEMNPC_EX, return unsigned int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 22; sb 23) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

unsigned int em44_check_normal(classEMNPC_EX* p0)
{
    if ((p0->mFree1 != 0)) {
        p0->mRno2 = 1;
        p0->mRno3 = 0;
        return 1;
    }
    else {
        return 0;
    }
}

#endif
