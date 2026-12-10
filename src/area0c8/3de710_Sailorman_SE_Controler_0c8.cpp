// Recovered from area0c8.cpp: Sailorman_SE_Controler_0c8 at 0x3de710, 256 bytes.
// three sailor sound countdowns; sailor_state static in .sdata

#ifndef RECOVERED_SAILORMAN_SE_CONTROLER_0C8_CPP
#define RECOVERED_SAILORMAN_SE_CONTROLER_0C8_CPP

// Recovered from area0c8.cpp: Sailorman_SE_Controler_0c8 at 0x3de710,
// 256 bytes. Plays the three sailors' sounds in turn. Each sailor has a
// countdown; when it reaches zero its sound is started again and the
// countdown restarts at 60. rno 0 staggers the first starts.

#include "include/vu0.h"

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);

// static signed char sailor_state[3] in the original function.
extern signed char sailor_state[3] __attribute__((section(".sdata")));

void Sailorman_SE_Controler_0c8(int rno)
{
    float sailor_pos[3][4] __attribute__((aligned(16))) = {
        {1192.0f, 2.0f, -732.0f, 1.0f},
        {471.0f, 2.0f, 743.0f, 1.0f},
        {-265.0f, 0.0f, -739.0f, 1.0f},
    };
    unsigned char i;

    if (rno == 0) {
        sailor_state[0] = 0;
        sailor_state[1] = 20;
        sailor_state[2] = 40;
    }
    for (i = 0; i < 3; i++) {
        if (sailor_state[i]) {
            se_call(0x14d0c00, 0xc82 + i, sailor_pos[i], 4, 0, 0);
            sailor_state[i]--;
        } else {
            se_call(0x14d0c00, 0xc82 + i, sailor_pos[i], 0, 0, 0);
            sailor_state[i] = 60;
        }
    }
}

#endif
