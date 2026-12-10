#ifndef RECOVERED_C_MOTION_BASE_REGIST_CPP
#define RECOVERED_C_MOTION_BASE_REGIST_CPP

#include "include/recovered_types.h"

// Recovered from c_motion_base.cpp: regist at 0x23af50, 52 bytes, linkage regist__16classMOTION_BASEFUi, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 152) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classMOTION_BASE,
// resolved through its base-class chain.

unsigned int classMOTION_BASE::regist(unsigned int p0)
{
    mAttribute = (mAttribute | 8);
    if (((mAttribute & 16) != 0)) {
        return (mResult & 3);
    }
    else {
        return mResult;
    }
}

#endif
