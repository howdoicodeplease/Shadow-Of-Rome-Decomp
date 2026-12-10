#ifndef RECOVERED_C_EMNPC_CORE_MOVE_START_CPP
#define RECOVERED_C_EMNPC_CORE_MOVE_START_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: move_start at 0x24a590, 40 bytes, linkage move_start__15classEMNPC_COREFi, return void.
//
// Retail code: 7 store(s) through the object or
// a derived base (sb 21; sb 22; sb 23; sw 1848; sb 1164; sb 1225; sb 1878) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::move_start(int p0)
{
    mRno1 = 1;
    mRno2 = 0;
    mRno3 = 0;
    if ((p0 != 0)) {
        *(unsigned int*)&mEmnpc_rno0 = 0;
    }
    mHold_damage_flag = 0;
    mGuard_flag = 0;
    mTalk_mask_flag = 0;
}

#endif
