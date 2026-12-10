// Recovered from area012.cpp: Snorer_move_012 at 0x39a480, 636 bytes.

#ifndef RECOVERED_SNORER_MOVE_012_CPP
#define RECOVERED_SNORER_MOVE_012_CPP

// Recovered from area012.cpp: Snorer_move_012 at 0x39a480, 636 bytes.
// Area 012 snoring sounds. On routine 0 the two snore timers start at a
// random point in their 150-frame cycle. Then, at check points 0 to 3 and 5,
// each snorer keeps its looping sound going and restarts it every 150
// frames; the second snorer sits in a different place at check point 5.

#include "include/vu0.h"

extern int DAT_004ec270;
extern unsigned short DAT_004b1f2c[2] __attribute__((section(".sdata")));

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void Snorer_move_012(int routine, unsigned char check_no)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    unsigned int type;

    if (routine == 0) {
        DAT_004b1f2c[0] = (unsigned int)RAND_STEP() % 150;
        DAT_004b1f2c[1] = (unsigned int)RAND_STEP() % 150;
    }
    switch (check_no) {
    case 0:
    case 1:
    case 2:
    case 3:
        pos0[0] = -184.0f;
        pos0[1] = 557.0f;
        pos0[2] = -4834.0f;
        pos0[3] = 1.0f;
        pos1[0] = 310.0f;
        pos1[3] = 1.0f;
        pos1[1] = 554.0f;
        pos1[2] = -3276.0f;
        if (DAT_004b1f2c[0] == 0) {
            DAT_004b1f2c[0] = 150;
            type = 0;
        } else {
            DAT_004b1f2c[0]--;
            type = 4;
        }
        se_call(0x14e0c00, 288, pos0, type, 0, 0);
        if (DAT_004b1f2c[1] == 0) {
            DAT_004b1f2c[1] = 150;
            type = 0;
        } else {
            DAT_004b1f2c[1]--;
            type = 4;
        }
        se_call(0x24e0c00, 289, pos1, type, 0, 0);
        break;
    case 4:
        break;
    case 5:
        pos0[0] = -184.0f;
        pos0[1] = 557.0f;
        pos0[2] = -4834.0f;
        pos0[3] = 1.0f;
        pos1[0] = 813.0f;
        pos1[3] = 1.0f;
        pos1[1] = 562.0f;
        pos1[2] = -3290.0f;
        if (DAT_004b1f2c[0] == 0) {
            DAT_004b1f2c[0] = 150;
            type = 0;
        } else {
            DAT_004b1f2c[0]--;
            type = 4;
        }
        se_call(0x14e0c00, 288, pos0, type, 0, 0);
        if (DAT_004b1f2c[1] == 0) {
            DAT_004b1f2c[1] = 150;
            type = 0;
        } else {
            DAT_004b1f2c[1]--;
            type = 4;
        }
        se_call(0x24e0c00, 289, pos1, type, 0, 0);
        break;
    }
}

#endif
