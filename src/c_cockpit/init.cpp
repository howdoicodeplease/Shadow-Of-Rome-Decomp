#ifndef RECOVERED_C_COCKPIT_INIT_CPP
#define RECOVERED_C_COCKPIT_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: classCOCKPIT::init at 0x20e360, 132 bytes.
// Straight-line initialiser: object fields first, then the fixed-address
// cockpit work block at 0x4ff878..0x4ff888 and 0x5039e0.

void classCOCKPIT::init()
{
    mItem_num = 0;
    mItem_cnt = 0;
    mRace_rno = 3;
    mRno0 = 0;
    mEntry_alpha_rate = 1.0f;
    mRno0 = 0;
    mpAnime_item_data = 0;
    mpAnime_moji_data = 0;
    mpAnime_data = 0;
    mRed_rever_cnt = 0;
    mBlue_rever_cnt = 0;
    mGreen_rever_cnt = 0;
    mYellow_rever_cnt = 0;
    *(signed char*)0x5039e1 = -1;
    *(unsigned int*)0x4ff884 = 0;
    *(unsigned int*)0x4ff87c = 0;
    *(unsigned int*)0x4ff880 = 0;
    *(unsigned int*)0x4ff888 = 0;
    *(unsigned char*)0x4ff878 = 0;
    *(unsigned char*)0x4ff879 = 0;
    *(unsigned char*)0x5039e0 = 0;
}

#endif
