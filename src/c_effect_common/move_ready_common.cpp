#ifndef RECOVERED_C_EFFECT_COMMON_MOVE_READY_COMMON_CPP
#define RECOVERED_C_EFFECT_COMMON_MOVE_READY_COMMON_CPP

#include "include/recovered_types.h"

// Recovered from c_effect_common.cpp: move_ready_common at 0x1ebd50, 12 bytes, linkage move_ready_common__19classEFC_SYS_COMMONFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 4; sw 24) ending in jr ra.
// Member names come from the DWARF record for classEFC_SYS_COMMON,
// resolved through its base-class chain.

void classEFC_SYS_COMMON::move_ready_common()
{
    mQuit_attr = 0;
    mEfc_ctrl_flag = 0;
}

#endif
