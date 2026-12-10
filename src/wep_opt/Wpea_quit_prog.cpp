#ifndef RECOVERED_WEP_OPT_WPEA_QUIT_PROG_CPP
#define RECOVERED_WEP_OPT_WPEA_QUIT_PROG_CPP

#include "include/recovered_types.h"

// Recovered from wep_opt.cpp: Wpea_quit_prog at 0x26bca0, 12 bytes, linkage Wpea_quit_prog__FP11classWEAPON, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 27) ending in jr ra.
// Member names come from the DWARF record for classWEAPON,
// resolved through its base-class chain.

void Wpea_quit_prog(classWEAPON* p0)
{
    p0->mFree3 = 1;
}

#endif
