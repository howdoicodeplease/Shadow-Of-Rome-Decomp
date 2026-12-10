#ifndef RECOVERED_C_ENEMY_MAN_APPEND_SET_RESET_CPP
#define RECOVERED_C_ENEMY_MAN_APPEND_SET_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: append_set_reset at 0x1d4440, 56 bytes, linkage append_set_reset__14classENEMY_MANFv, return void.
//
// Retail code: 7 store(s) through the object or
// a derived base (sw 596; sw 844; sw 848; sw 852; sw 856; sw 860; sw 864) ending in jr ra.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::append_set_reset()
{
    mAppend_set_flag = 0;
    mAppend_rest_num[0] = mAppend_num[0];
    mAppend_rest_num[1] = mAppend_num[1];
    mAppend_rest_num[2] = mAppend_num[2];
    mAppend_rest_num[3] = mAppend_num[3];
    mAppend_rest_num[4] = mAppend_num[4];
    mAppend_rest_num[5] = mAppend_num[5];
}

#endif
