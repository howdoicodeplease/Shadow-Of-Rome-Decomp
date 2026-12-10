// Recovered from ctrl01.cpp: control_dir_set at 0x29b2e0, 424 bytes.
// chariot steering; table DAT_0045b140 by defsym; !x for the float zero test (c.eq operand order)

// control_dir_set  0x29b2e0  (424 bytes)
// Chariot steering: when the player rides a moving ctrl01 vehicle and leans
// the stick sideways past a dead zone, the vehicle turns (more at low speed)
// and its velocity is rotated to match.

#ifndef RECOVERED_CONTROL_DIR_SET_CPP
#define RECOVERED_CONTROL_DIR_SET_CPP

#include "include/vu0.h"

extern float DAT_0045b140[];

struct CTRL01_HORSE {
    unsigned char _pad_0[0x5f];
    signed char mType;              // +0x5f
};

class classCTRL;

struct CTRL01_FREE {
    classCTRL *pRace_ctrl;          // +0x0
};

class classCTRL {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x240 - 0xb4];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x3a4 - 0x250];
    void *mpFree;                   // +0x3a4
};

class classPLAYER {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x240 - 0xb4];
    float m240;                     // +0x240
    unsigned char _pad_244[0x38c - 0x244];
    classCTRL *mpRide;              // +0x38c
    unsigned char _pad_390[0x6b0 - 0x390];
    float mInp_spd;                 // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mInp_dir;                 // +0x6bc
};

void Vu0_make_matrix_Y(float (*mat)[4], short dir);

void control_dir_set(classPLAYER *pPl)
{
    classCTRL *pCtrl;
    sceVu0FMATRIX mat;
    float inp_spd;
    int inp_dir;
    int data;
    int dir_y0;

    pPl->m240 = 0.0f;
    pCtrl = pPl->mpRide;
    if (!pCtrl) {
        return;
    }
    inp_dir = ((pPl->mDir_y - pPl->mInp_dir) + 512) & 0xfff;
    inp_spd = pPl->mInp_spd;
    if (!pCtrl->mSpd[2]) {
        return;
    }
    if (inp_spd <= 2.0f) {
        return;
    }
    switch (inp_dir >> 10) {
    case 1:
        data = inp_spd - 2.0f;
        break;
    case 3:
        data = 2.0f - inp_spd;
        break;
    default:
        data = 0;
        break;
    }
    data = (data * (int)(60.0f - pCtrl->mSpd[2]
                             / DAT_0045b140[((CTRL01_HORSE *)((classCTRL *)((CTRL01_FREE *)pCtrl->mpFree)->pRace_ctrl)->mpFree)->mType]
                             / 2.0f)) / 32;
    if (data) {
        dir_y0 = pCtrl->mDir_y;
        pCtrl->mDir_y = (dir_y0 - data) & 0xfff;
        Vu0_make_matrix_Y(mat, data * 48 / 50);
        sceVu0ApplyMatrix(pCtrl->mSpd, mat, pCtrl->mSpd);
        if (pCtrl->mSpd[2] < 0.0f) {
            pCtrl->mSpd[2] = 0.0f;
        }
    }
}

#endif
