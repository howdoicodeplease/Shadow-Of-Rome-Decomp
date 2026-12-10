#ifndef RECOVERED_C_EMNPC_CORE_TALK_QUIT_CPP
#define RECOVERED_C_EMNPC_CORE_TALK_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: talk_quit at 0x249f20, 44 bytes, linkage talk_quit__15classEMNPC_COREFv, return void.
//
// Retail code: 9 store(s) through the object or
// a derived base (sb 1877; sb 1910; sb 21; sb 22; sb 23; sw 1848; sb 1164; sb 1225; sb 1878) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::talk_quit()
{
    mTalk_start_flag = 0;
    mTalk_check_flag = 1;
    mRno1 = 1;
    mRno2 = 0;
    mRno3 = 0;
    *(unsigned int*)&mEmnpc_rno0 = 0;
    mHold_damage_flag = 0;
    mGuard_flag = 0;
    mTalk_mask_flag = 0;
}

#endif
