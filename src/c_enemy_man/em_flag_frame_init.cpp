#ifndef RECOVERED_C_ENEMY_MAN_EM_FLAG_FRAME_INIT_CPP
#define RECOVERED_C_ENEMY_MAN_EM_FLAG_FRAME_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: em_flag_frame_init at 0x1d3710, 16 bytes, linkage em_flag_frame_init__14classENEMY_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 572; sw 540) ending in jr ra.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::em_flag_frame_init()
{
    mEnemy_flag_old[0] = mEnemy_flag[0];
    mEnemy_flag[0] = 0;
}

#endif
