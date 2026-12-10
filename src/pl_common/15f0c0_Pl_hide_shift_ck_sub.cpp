// Recovered from pl_common.cpp: Pl_hide_shift_ck_sub at 0x15f0c0, 540 bytes.
// Pl_hide_shift_ck_sub

#ifndef RECOVERED_PL_HIDE_SHIFT_CK_SUB_CPP
#define RECOVERED_PL_HIDE_SHIFT_CK_SUB_CPP

// Recovered from pl_common.cpp: Pl_hide_shift_ck_sub at 0x15f0c0, 540
// bytes. Checks whether the player can slide along a hiding wall. The
// wall must be found in the given direction (or 512 either side of it).
// Then three lines must all hit the scenery: from the player's position
// raised by the height, and from points to either side of it, each
// pushed out along the hiding direction. Returns 1 when they all hit.

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x7b0 - 0xa0];
    int mHide_dir_y;               // +0x7b0
};

extern float DAT_004290f0[4];
extern float DAT_004290e0[4];
extern classADJ_SCR_MAN * DAT_004bd8c0;

extern "C" unsigned int pl_hide_ck_common00(classPLAYER *, int, unsigned int);
extern "C" void RotVectorY(float *, float *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

unsigned int Pl_hide_shift_ck_sub(classPLAYER * pPl, float height, short adj_dir_y, unsigned int mode)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;

    if (pl_hide_ck_common00(pPl, adj_dir_y, mode) || pl_hide_ck_common00(pPl, adj_dir_y + 512, mode)
        || pl_hide_ck_common00(pPl, adj_dir_y - 512, mode)) {
        RotVectorY(pos0, DAT_004290f0, pPl->mHide_dir_y);
        sceVu0CopyVector(pos1, pPl->mPos);
        pos1[1] += height;
        sceVu0AddVector(pos2, pos1, pos0);
        if (!Adj_scr_line_check(DAT_004bd8c0, 269, pos2, pos1, 0, 0)) {
            return 0;
        }
        RotVectorY(pos1, DAT_004290e0, pPl->mHide_dir_y - 1024);
        sceVu0AddVector(pos1, pos1, pPl->mPos);
        pos1[1] += height;
        sceVu0AddVector(pos2, pos1, pos0);
        if (!Adj_scr_line_check(DAT_004bd8c0, 269, pos2, pos1, 0, 0)) {
            return 0;
        }
        RotVectorY(pos1, DAT_004290e0, pPl->mHide_dir_y + 1024);
        sceVu0AddVector(pos1, pos1, pPl->mPos);
        pos1[1] += height;
        sceVu0AddVector(pos2, pos1, pos0);
        if (!Adj_scr_line_check(DAT_004bd8c0, 269, pos2, pos1, 0, 0)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

#endif
