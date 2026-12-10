#ifndef RECOVERED_OM44_OM44_QUIT_PROG_CPP
#define RECOVERED_OM44_OM44_QUIT_PROG_CPP

#include "include/recovered_types.h"

// Recovered from om44.cpp: Om44_quit_prog at 0x3e2860, 40 bytes, linkage Om44_quit_prog__FP7classOM, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 0; sb 20; sb 21; sb 22; sb 23) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void Om44_quit_prog(classOM* p0)
{
    p0->mBe_flag = ((unsigned int)(p0->mBe_flag) | 16);
    p0->mRno0 = 2;
    p0->mRno1 = 1;
    p0->mRno2 = 0;
    p0->mRno3 = 0;
}

#endif
