#ifndef RECOVERED_WEP_OPT_WPBC_INIT_PROG_CPP
#define RECOVERED_WEP_OPT_WPBC_INIT_PROG_CPP

#include "include/recovered_types.h"

// Recovered from wep_opt.cpp: Wpbc_init_prog at 0x26c810, 40 bytes, linkage Wpbc_init_prog__FP11classWEAPON, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 1344; sb 1344) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classWEAPON,
// resolved through its base-class chain.

void Wpbc_init_prog(classWEAPON* p0)
{
    if ((p0->mKind == 1)) {
        p0->mWep_free[0] = 1;
    }
    else {
        p0->mWep_free[0] = 0;
    }
}

#endif
