// Recovered from c_adj_scr.cpp: floor_check at 0x154640, 348 bytes.
// floor_check: clone of cross_check plus swap

// Recovered from c_adj_scr.cpp: floor_check at 0x154640, 348 bytes.
// Finds the floor height under this line. The end points are built as in
// cross_check (offset rotated by the owner's Y angle for owner types 0, 1,
// 2, 4 and 8), swapped so the first is the higher one, and passed to the
// floor height check. The hit height goes to *pHeight.

#ifndef RECOVERED_FLOOR_CHECK_CPP
#define RECOVERED_FLOOR_CHECK_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

struct ADJ_SCR_OWNER {
    unsigned char _pad_0[1];
    unsigned char mType;            // +0x1
    unsigned char _pad_2[0xb0];
    short mRot_y;                   // +0xb2
};

int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);
void Vu0_make_matrix_Y(float (*m)[4], short rot);

class classADJ_SCR_LINE {
public:
    classADJ_SCR_MAN *pManager;     // +0x0
    ADJ_SCR_OWNER *mpOwner;         // +0x4
    float *mpPos0;                  // +0x8
    float *mpPos1;                  // +0xc
    unsigned char _pad_10[0x20];
    sceVu0FVECTOR mPos0;            // +0x30
    sceVu0FVECTOR mPos1;            // +0x40
    sceVu0FVECTOR mOffset;          // +0x50
    signed char mMode;              // +0x60
    int floor_check(float *pHeight);
};

int classADJ_SCR_LINE::floor_check(float *pHeight)
{
    sceVu0FVECTOR dummy_vec;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR tmp;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR line_offset;
    int ret;

    ADJ_SCR_OWNER *pOwner = mpOwner;
    sceVu0CopyVector(line_offset, mOffset);
    if (pOwner != 0) {
        switch (pOwner->mType) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 8: {
            sceVu0FMATRIX m;
            Vu0_make_matrix_Y(m, pOwner->mRot_y);
            sceVu0ApplyMatrix(line_offset, m, mOffset);
            break;
        }
        }
    }
    if (mMode == 0) {
        sceVu0AddVector(pos0, mpPos0, line_offset);
        sceVu0AddVector(pos1, mpPos1, line_offset);
    } else {
        sceVu0AddVector(pos0, mPos0, line_offset);
        sceVu0AddVector(pos1, mPos1, line_offset);
    }
    if (!(pos1[1] <= pos0[1])) {
        sceVu0CopyVector(tmp, pos0);
        sceVu0CopyVector(pos0, pos1);
        sceVu0CopyVector(pos1, tmp);
    }
    ret = Adj_scr_floor_height_check_main(pManager, pos0, pos1, (float (*)[4])is_pos, (float (*)[4])dummy_vec);
    *pHeight = is_pos[1];
    return ret;
}

#endif
