// Recovered from pl_common.cpp: pl_hide_ck_common00 at 0x15f9f0, 684 bytes.
// pl_hide_ck_common00

#ifndef RECOVERED_PL_HIDE_CK_COMMON00_CPP
#define RECOVERED_PL_HIDE_CK_COMMON00_CPP

// Recovered from pl_common.cpp: pl_hide_ck_common00 at 0x15f9f0, 684
// bytes. Checks for a wall to hide against ahead of the player (the reach
// depends on a condition bit). Mode 0 casts a line at chest height and
// another 80 units lower; both must hit walls facing within 16 of each
// other. Other modes cast one line lower down. On success it stores the
// direction to face (away from the wall) and returns 1.

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition1;     // +0x028
    unsigned char _pad_30[0x90 - 0x30];
    sceVu0FVECTOR mPos;            // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0x0b2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                 // +0x300
    unsigned char _pad_304[0x780 - 0x304];
    sceVu0FVECTOR mHide_pos;       // +0x780
    unsigned char _pad_790[0x7a0 - 0x790];
    sceVu0FVECTOR mHide_norm;      // +0x7a0
    int mHide_dir_y;               // +0x7b0
};

extern classADJ_SCR_MAN * Adjline;
extern float DAT_004290d0[4];
extern float DAT_004290f0[4];

extern "C" void RotVectorY(float *, float *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float *, float *);
// atan2 of x over z.
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl_hide_ck_common00(classPLAYER * pPl, int adj_dir_y, unsigned int mode)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;
    short dir_y0;
    short dir_y1;
    short dir_y2;

    sceVu0CopyVector(pos0, pPl->mPos);
    if (pPl->mCondition1 & 0x100) {
        RotVectorY(pos1, DAT_004290d0, pPl->mDir_y + adj_dir_y);
    } else {
        RotVectorY(pos1, DAT_004290f0, pPl->mDir_y + adj_dir_y);
    }
    if (!mode) {
        pos0[1] += pPl->mHeight - 20.0f;
        sceVu0AddVector(pos2, pos1, pos0);
        if (!Adj_scr_line_check(Adjline, 269, pos2, pos0, pPl->mHide_pos, pPl->mHide_norm)) {
            return 0;
        }
        dir_y0 = ((int)(651.8986f * FUN_0011f840(pPl->mHide_norm[0], pPl->mHide_norm[2])) + 2048) & 0xfff;
        pos0[1] -= 80.0f;
        pos2[1] -= 80.0f;
    } else {
        pos0[1] += pPl->mHeight - 100.0f;
        sceVu0AddVector(pos2, pos1, pos0);
    }
    if (Adj_scr_line_check(Adjline, 269, pos2, pos0, pPl->mHide_pos, pPl->mHide_norm)) {
        dir_y1 = ((int)(651.8986f * FUN_0011f840(pPl->mHide_norm[0], pPl->mHide_norm[2])) + 2048) & 0xfff;
        if (!mode) {
            if (ABS(dir_y2 = Dir_diff_get(dir_y0, dir_y1)) < 16) {
                pPl->mHide_dir_y = dir_y0 + dir_y2;
                return 1;
            }
        } else {
            pPl->mHide_dir_y = dir_y1;
            return 1;
        }
    }
    return 0;
}

#endif
