#ifndef RECOVERED_C_EMNPC_CORE_BURNED_CHANGE_SET_CPP
#define RECOVERED_C_EMNPC_CORE_BURNED_CHANGE_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: burned_change_set at 0x248e20, 40 bytes, linkage burned_change_set__15classEMNPC_COREFi, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 1921; sb 1922; sb 1922) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::burned_change_set(int p0)
{
    mBurned_die_flag = 1;
    if ((p0 == 0)) {
        mBurned_color = 127;
    }
    else {
        mBurned_color = 24;
    }
}

#endif
