// Recovered from area0c6.cpp: Sailorman_SE_Controler_0c6 at 0x3e4900, 256 bytes.

// Recovered from area0c6.cpp: Sailorman_SE_Controler_0c6 at 0x3e4900, 256 bytes.
// Sailor voice sounds for area 0c6: on init staggers the three timers
// (0, 20, 40 frames); each frame a sailor whose timer is running keeps its
// sound updated and counts down, and one whose timer ran out restarts its
// sound and waits 60 frames.

#ifndef RECOVERED_SAILORMAN_SE_CONTROLER_0C6_CPP
#define RECOVERED_SAILORMAN_SE_CONTROLER_0C6_CPP

#include "include/vu0.h"

extern signed char DAT_004b2018[3] __attribute__((section(".sdata")));

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);

void Sailorman_SE_Controler_0c6(int rno)
{
    sceVu0FVECTOR sailor_pos[3] = {
        { 1215.0f, 2.0f, -735.0f, 1.0f },
        { 880.0f, 2.0f, 753.0f, 1.0f },
        { -219.0f, 2.0f, -761.0f, 1.0f },
    };
    unsigned char i;

    if (rno == 0) {
        DAT_004b2018[0] = 0;
        DAT_004b2018[1] = 20;
        DAT_004b2018[2] = 40;
    }
    for (i = 0; i < 3; i++) {
        if (DAT_004b2018[i]) {
            se_call(0x14d0c00, i + 3170, sailor_pos[i], 4, 0, 0);
            DAT_004b2018[i]--;
        } else {
            se_call(0x14d0c00, i + 3170, sailor_pos[i], 0, 0, 0);
            DAT_004b2018[i] = 60;
        }
    }
}

#endif
