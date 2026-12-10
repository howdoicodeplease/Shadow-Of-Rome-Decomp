// Recovered from pl10.cpp: pl10_move_hide_walk_sub at 0x2862f0, 468 bytes.
// pos1 declared before pos0 for stack order

// pl10_move_hide_walk_sub at 0x2862f0, 468 bytes.

#ifndef RECOVERED_PL10_MOVE_HIDE_WALK_SUB_CPP
#define RECOVERED_PL10_MOVE_HIDE_WALK_SUB_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x300 - 0xa0];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x780 - 0x304];
    sceVu0FVECTOR mHide_pos[2];     // +0x780
    sceVu0FVECTOR mHide_norm[1];    // +0x7a0
    int mHide_dir;                  // +0x7b0
};

extern classADJ_SCR_MAN *DAT_004bd8c0;
extern sceVu0FVECTOR DAT_00459880;
extern sceVu0FVECTOR DAT_00459890;

void RotVectorY(float *, float *, short);
int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float (*)[4], float (*)[4]);
extern "C" float FUN_0011f840(float, float);
int Dir_diff_get(int, int);
int Dir_value_get(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void pl10_move_hide_walk_sub(classPLAYER * pPl, int mode)
{
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos0;
    short dir_y;

    if (!pPl->mRno3) {
        RotVectorY(pos1, DAT_00459880, pPl->mHide_dir + 0x400);
    } else {
        RotVectorY(pos1, DAT_00459880, pPl->mHide_dir - 0x400);
    }
    sceVu0AddVector(pos1, pos1, pPl->mPos);
    if (!mode) {
        pos1[1] += pPl->mHeight - 20.0f;
    } else {
        pos1[1] += pPl->mHeight - 100.0f;
    }
    RotVectorY(pos0, DAT_00459890, pPl->mHide_dir);
    sceVu0AddVector(pos0, pos0, pos1);
    if (Adj_scr_line_check(DAT_004bd8c0, 269, pos0, pos1, pPl->mHide_pos, pPl->mHide_norm)) {
        dir_y = ((int)(FUN_0011f840(pPl->mHide_norm[0][0], pPl->mHide_norm[0][2]) * 651.8986206054688f) + 0x800) & 0xfff;
        if (ABS(Dir_diff_get(pPl->mHide_dir, dir_y)) < 0x400) {
            pPl->mHide_dir = (pPl->mHide_dir + Dir_value_get(dir_y - pPl->mHide_dir) / 2) & 0xfff;
        }
    }
}

#endif
