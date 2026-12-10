// Recovered from ctrl1d.cpp: ctrl1d_move_honey at 0x38b9a0, 356 bytes.
// group3 clean C

#ifndef RECOVERED_CTRL1D_MOVE_HONEY_CPP
#define RECOVERED_CTRL1D_MOVE_HONEY_CPP

// ctrl1d_move_honey at 0x38b9a0 (ctrl1d.cpp).

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x272 - 0xa0];
    short m272;                     // +0x272
};

struct CTRL1D_FREE {
    sceVu0FVECTOR mPos;             // +0x0
    classOBJ_MODEL * mpTarget;      // +0x10
    classOBJ_MODEL * mpNear;        // +0x14
};

class classCTRL {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2f0];
    CTRL1D_FREE * mpFree;           // +0x3a4
};

extern unsigned int DAT_00552230[];
short Calc_homing_dir_y(float *pos0, float *pos1, short dir, short spd);
void Pos_set(classOBJ_MODEL *pObj, float spd_x, float spd_y, float spd_z);

static inline float ctrl1d_fabs(float x)
{
    return x < 0.0f ? -x : x;
}

void ctrl1d_move_honey(classCTRL * pCtrl)
{
    CTRL1D_FREE * pCf;

    pCf = pCtrl->mpFree;
    if (pCtrl->m18 != 0) {
        return;
    }
    if (pCf->mpNear->mFlag & 8) {
        pCf->mpNear = 0;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    } else {
        float y = 20.0f + pCf->mpNear->mPos[1];
        if (ctrl1d_fabs(pCtrl->mPos[1] - y) < 2.0f) {
            pCtrl->mPos[1] = y;
        } else if (pCtrl->mPos[1] - y > 0.0f) {
            pCtrl->mPos[1] -= 2.0f;
        } else {
            pCtrl->mPos[1] += 2.0f;
        }
        pCtrl->mDir_y = (pCtrl->mDir_y + Calc_homing_dir_y(pCtrl->mPos, pCf->mpNear->mPos, pCtrl->mDir_y, 192)) & 0xfff;
        Pos_set((classOBJ_MODEL *)pCtrl, 0.0f, 0.0f, 4.0f);
        pCf->mpNear->m272--;
    }
    DAT_00552230[0] &= ~0x20000000;
}

#endif
