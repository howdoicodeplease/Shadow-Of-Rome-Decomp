#ifndef RECOVERED_C_ENEMY_MAN_LIVE_NUM_ENTRY_CPP
#define RECOVERED_C_ENEMY_MAN_LIVE_NUM_ENTRY_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: live_num_entry at 0x1d2f90, 56 bytes, linkage live_num_entry__14classENEMY_MANFP15classEMNPC_CORE, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 748; sb 1989) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::live_num_entry(classEMNPC_CORE* p0)
{
    if ((p0->mLive_num_entry_flag == 0)) {
        mLive_num[p0->mChar_group] = (mLive_num[p0->mChar_group] + 1);
        p0->mLive_num_entry_flag = 1;
    }
}

#endif
