#ifndef RECOVERED_PL03_PL03_CHECK_DEMO_START_CPP
#define RECOVERED_PL03_PL03_CHECK_DEMO_START_CPP

#include "include/recovered_types.h"

// Recovered from pl03.cpp: pl03_check_demo_start at 0x2af7c0, 64 bytes, linkage pl03_check_demo_start__FP11classPLAYER, return unsigned int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 20) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classPLAYER,
// resolved through its base-class chain.

unsigned int pl03_check_demo_start(classPLAYER* p0)
{
    if ((*(unsigned char*)((char *)*(unsigned int*)((char *)*(unsigned int*)((char *)*(unsigned int*)((char *)*(unsigned int*)&p0->mpParent + 932) + 0) + 932) + 66) != 0)) {
        *(unsigned int*)&p0->mRno0 = p0->mRno0;
        return 1;
    }
    else {
        return 0;
    }
}

#endif
