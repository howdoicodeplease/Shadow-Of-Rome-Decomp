#ifndef RECOVERED_C_SCREEN_EFFECT_QUAKE_ON_CPP
#define RECOVERED_C_SCREEN_EFFECT_QUAKE_ON_CPP

#include "include/recovered_types.h"

// Recovered from c_screen_effect.cpp: quake_on at 0x158cd0, 64 bytes, linkage quake_on__18classSCREEN_EFFECTFUcUsUsUs, return void.
//
// Retail code: 8 store(s) through the object or
// a derived base (sw 4; sb 80; sh 82; sh 84; sh 86; sh 88; sh 86; sh 88) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSCREEN_EFFECT,
// resolved through its base-class chain.

void classSCREEN_EFFECT::quake_on(unsigned char p0, unsigned short p1, unsigned short p2, unsigned short p3)
{
    mEntry_flag = (mEntry_flag | 256);
    mQuake_dir_flag = p0;
    mQuake_x = p1;
    mQuake_y = p2;
    if (((p3 & 65535) == 0)) {
        mQuake_timer = -1;
        mQuake_timer_max = -1;
    }
    else {
        mQuake_timer = p3;
        mQuake_timer_max = p3;
    }
}

#endif
