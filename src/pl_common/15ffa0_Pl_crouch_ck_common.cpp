// Recovered from pl_common.cpp: Pl_crouch_ck_common at 0x15ffa0, 268 bytes.
// four-direction crouch line check; Vu0CopyVector

#ifndef RECOVERED_PL_CROUCH_CK_COMMON_CPP
#define RECOVERED_PL_CROUCH_CK_COMMON_CPP

// Recovered from pl_common.cpp: Pl_crouch_ck_common at 0x15ffa0, 268 bytes.
// Looks 30 units out in the four directions around the player (skipping
// the back when mCondition_old bit 8 is set) and reports 1 when a screen
// line from half height to full height is blocked in any of them.

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition_old;   // +0x028
    unsigned char _pad_30[0x90 - 0x30];
    sceVu0FVECTOR mPos;             // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0x0b2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                  // +0x300
};

// {0, 0, 30, 0}: 30 units ahead.
extern sceVu0FVECTOR DAT_004290a0;
extern classADJ_SCR_MAN * pAdj_scr_man;

void RotVectorY(float *, float *, short);
int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

unsigned int Pl_crouch_ck_common(classPLAYER * pPl)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    int d0;

    for (d0 = 0; d0 < 4; d0++) {
        if (d0 == 2 && (pPl->mCondition_old & 0x100)) {
            continue;
        }
        RotVectorY(pos0, DAT_004290a0, pPl->mDir_y + d0 * 0x400);
        sceVu0AddVector(pos0, pos0, pPl->mPos);
        Vu0CopyVector(pos1, pos0);
        pos0[1] += pPl->mHeight;
        pos1[1] += pPl->mHeight / 2.0f;
        if (Adj_scr_line_check(pAdj_scr_man, 9, pos1, pos0, 0, 0)) {
            return 1;
        }
    }
    return 0;
}

#endif
