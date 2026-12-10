// Recovered from c_adj_scr.cpp: cross_check at 0x1547a0, 304 bytes.
// cross_check: owner read before the vector copy

// Recovered from c_adj_scr.cpp: cross_check at 0x1547a0, 304 bytes.
// Tests this line against the adjust-screen collision. The line offset is
// rotated by the owner's Y angle when the owner is of type 0, 1, 2, 4 or 8.
// The two end points then come either from the owner's positions (mode 0)
// or from the line's own points, each moved by the offset.

#ifndef RECOVERED_CROSS_CHECK_CPP
#define RECOVERED_CROSS_CHECK_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

struct ADJ_SCR_OWNER {
    unsigned char _pad_0[1];
    unsigned char mType;            // +0x1
    unsigned char _pad_2[0xb0];
    short mRot_y;                   // +0xb2
};

int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float (*)[4], float (*)[4]);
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
    int cross_check(unsigned int opt_flag, float *is_pos, float *is_normal);
};

int classADJ_SCR_LINE::cross_check(unsigned int opt_flag, float *is_pos, float *is_normal)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR line_offset;
    int flag;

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
    flag = Adj_scr_line_check(pManager, opt_flag, pos0, pos1, (float (*)[4])is_pos, (float (*)[4])is_normal);
    return flag;
}

#endif
