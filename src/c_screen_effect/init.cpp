#ifndef RECOVERED_C_SCREEN_EFFECT_INIT_CPP
#define RECOVERED_C_SCREEN_EFFECT_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_screen_effect.cpp: init at 0x158f70, 20 bytes, linkage init__18classSCREEN_EFFECTFv, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sw 0; sw 4; sh 12; sh 14) ending in jr ra.
// Member names come from the DWARF record for classSCREEN_EFFECT,
// resolved through its base-class chain.

void classSCREEN_EFFECT::init()
{
    mpScr_efc_head = 0;
    mEntry_flag = 0;
    mDisp_user_set_x = 0;
    mDisp_user_set_y = 0;
}

#endif
