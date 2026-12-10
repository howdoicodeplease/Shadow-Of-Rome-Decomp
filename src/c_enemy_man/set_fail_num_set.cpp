#ifndef RECOVERED_C_ENEMY_MAN_SET_FAIL_NUM_SET_CPP
#define RECOVERED_C_ENEMY_MAN_SET_FAIL_NUM_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: set_fail_num_set at 0x1d3080, 28 bytes, linkage set_fail_num_set__14classENEMY_MANFP15classEMNPC_CORE, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 892) ending in jr ra.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::set_fail_num_set(classEMNPC_CORE* p0)
{
    mScene_set_fail_cnt[p0->mChar_group] = (mScene_set_fail_cnt[p0->mChar_group] + 1);
}

#endif
