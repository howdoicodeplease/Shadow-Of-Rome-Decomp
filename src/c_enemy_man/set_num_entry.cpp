#ifndef RECOVERED_C_ENEMY_MAN_SET_NUM_ENTRY_CPP
#define RECOVERED_C_ENEMY_MAN_SET_NUM_ENTRY_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: set_num_entry at 0x1d3010, 56 bytes, linkage set_num_entry__14classENEMY_MANFP15classEMNPC_CORE, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 628; sb 1988) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::set_num_entry(classEMNPC_CORE* p0)
{
    if ((p0->mSet_num_entry_flag == 0)) {
        mScene_set_num[p0->mChar_group] = (mScene_set_num[p0->mChar_group] + 1);
        p0->mSet_num_entry_flag = 1;
    }
}

#endif
