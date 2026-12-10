// Recovered from pl_common.cpp: Pl_analog_data_get at 0x159310, 260 bytes.
// Pl_analog_data_get matched (group2)

#ifndef RECOVERED_PL_ANALOG_DATA_GET_CPP
#define RECOVERED_PL_ANALOG_DATA_GET_CPP

// Pl_analog_data_get at 0x159310 (pl_common.cpp).

#include "include/vu0.h"

class classPAD;
struct PAD_DATA;

struct PL_MOVE_INPUT {
    sceVu0FVECTOR mPos;            // +0x0
    float mDist;                   // +0x10
    unsigned char _pad_14[4];
    float mRad;                    // +0x18
    short mDir;                    // +0x1c
};

class classPLAYER {
public:
    unsigned char _pad_0[0x6a0];
    PL_MOVE_INPUT mInput;          // +0x6a0
    unsigned char _pad_6c0[2];
    unsigned char mPad_no;         // +0x6c2
    unsigned char _pad_6c3[0x7c8 - 0x6c3];
    unsigned char mPad_data[1];    // +0x7c8
};

extern classPAD DAT_004bc400;
extern short DAT_0052330a;
extern short DAT_004c8b62;

extern "C" void analog_rad_dist_get(classPAD *, PAD_DATA *, int, int, float *, float *, float);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" short Dir_get(float, float, float, float);

void Pl_analog_data_get(classPLAYER * pPl, int lr_flg, float dankai, float * pos)
{
    PL_MOVE_INPUT * pInput;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR fv;
    short cam;

    pInput = &pPl->mInput;
    cam = DAT_0052330a;
    analog_rad_dist_get(&DAT_004bc400, (PAD_DATA *)pPl->mPad_data, pPl->mPad_no, lr_flg, &pInput->mRad, &pInput->mDist, dankai);
    fv[3] = 0.0f;
    fv[1] = 0.0f;
    fv[0] = 0.0f;
    fv[2] = pInput->mDist;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, pInput->mRad);
    sceVu0ApplyMatrix(fv, mat, fv);
    Vu0_make_matrix_Y(mat, (DAT_004c8b62 - cam + 2048) & 0xfff);
    sceVu0ApplyMatrix(fv, mat, fv);
    sceVu0AddVector(pInput->mPos, pos, fv);
    pInput->mPos[3] = 1.0f;
    pInput->mDir = Dir_get(pos[0], pos[2], pInput->mPos[0], pInput->mPos[2]);
}

#endif
