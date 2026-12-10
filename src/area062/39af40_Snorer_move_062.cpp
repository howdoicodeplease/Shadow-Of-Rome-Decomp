// Recovered from area062.cpp: Snorer_move_062 at 0x39af40, 872 bytes.
// Snorer 062: 10 random timers, 9 snorer positions, case 1 falls into case 0

#ifndef RECOVERED_SNORER_MOVE_062_CPP
#define RECOVERED_SNORER_MOVE_062_CPP

#include "include/vu0.h"

extern int DAT_004ec270;
extern unsigned short DAT_0055fc70[10];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define RAND_STEP() (DAT_004ec270 =     ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void Snorer_move_062(int routine, unsigned char check_no)
{
    sceVu0FVECTOR pos1[9];
    sceVu0FVECTOR pos0;
    unsigned int type;
    unsigned char i;

    if (routine == 0) {
        for (i = 0; i < 10; i++) {
            DAT_0055fc70[i] = (unsigned int)RAND_STEP() % 150;
        }
    }
    pos1[0][0] = -357.0f;
    pos1[0][1] = 552.0f;
    pos1[0][2] = -4587.0f;
    pos1[0][3] = 1.0f;
    pos1[1][0] = 300.0f;
    pos1[1][1] = 553.0f;
    pos1[1][2] = -3329.0f;
    pos1[1][3] = 1.0f;
    pos1[2][0] = 656.0f;
    pos1[2][1] = 543.0f;
    pos1[2][2] = -4583.0f;
    pos1[2][3] = 1.0f;
    pos1[3][0] = 305.0f;
    pos1[3][1] = 549.0f;
    pos1[3][2] = -4820.0f;
    pos1[3][3] = 1.0f;
    pos1[4][0] = 816.0f;
    pos1[4][1] = 555.0f;
    pos1[4][2] = -3306.0f;
    pos1[4][3] = 1.0f;
    pos1[5][0] = 1314.0f;
    pos1[5][1] = 558.0f;
    pos1[5][2] = -3569.0f;
    pos1[5][3] = 1.0f;
    pos1[6][0] = 1656.0f;
    pos1[6][1] = 546.0f;
    pos1[6][2] = -3300.0f;
    pos1[6][3] = 1.0f;
    pos1[7][0] = 1314.0f;
    pos1[7][1] = 552.0f;
    pos1[7][2] = -4571.0f;
    pos1[7][3] = 1.0f;
    pos1[8][0] = 1307.0f;
    pos1[8][1] = 552.0f;
    pos1[8][2] = -4823.0f;
    pos1[8][3] = 1.0f;
    switch (check_no) {
    case 1:
        pos0[0] = -1194.0f;
        pos0[1] = 555.0f;
        pos0[2] = -4728.0f;
        pos0[3] = 1.0f;
        if (DAT_0055fc70[9] == 0) {
            DAT_0055fc70[9] = 150;
            type = 0;
        } else {
            DAT_0055fc70[9]--;
            type = 4;
        }
        se_call(0x14e0c00, 297, pos0, type, 0, 0);
    case 0:
        for (i = 0; i < 9; i++) {
            if (DAT_0055fc70[i] == 0) {
                DAT_0055fc70[i] = 150;
                type = 0;
            } else {
                DAT_0055fc70[i]--;
                type = 4;
            }
            se_call(((i + 1) << 24) | 0x4e0c00, 288 + i, pos1[i], type, 0, 0);
        }
        break;
    }
}

#endif
