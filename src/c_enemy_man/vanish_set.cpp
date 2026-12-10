#ifndef RECOVERED_C_ENEMY_MAN_VANISH_SET_CPP
#define RECOVERED_C_ENEMY_MAN_VANISH_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: vanish_set at 0x1d30a0, 28 bytes, linkage vanish_set__14classENEMY_MANFP15classEMNPC_CORE, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 700) ending in jr ra.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::vanish_set(classEMNPC_CORE* p0)
{
    mScene_vanish_cnt[p0->mChar_group] = (mScene_vanish_cnt[p0->mChar_group] + 1);
}

#endif
