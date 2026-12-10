// Recovered from c_character.cpp: hold_pos_set at 0x1b4480, 212 bytes.

// Recovered from c_character.cpp: classCHARACTER::hold_pos_set at 0x1b4480, 212 bytes.
// Re-anchors a held character to its holder: the hold offset accumulates this
// character's motion step (rotated by its yaw) minus the holder's, then the
// position becomes the holder's position plus that offset.

#ifndef RECOVERED_HOLD_POS_SET_CPP
#define RECOVERED_HOLD_POS_SET_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    void move_sub_get(float *, unsigned int);
};

class classADJ_SCR {
public:
    void prepare(void);
};

void Vu0_make_matrix_Y(float (*)[4], short);

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                     // +0x90
    sceVu0FVECTOR mOld_pos;                 // +0xa0
    unsigned char _pad_b0[2];
    short mAng_y;                           // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;    // +0x21c
    unsigned char _pad_220[0x3b0 - 0x220];
    classADJ_SCR mAdj_scr;                  // +0x3b0
    unsigned char _pad_3b1[0x4a0 - 0x3b1];
    sceVu0FVECTOR mHold_ofs;                // +0x4a0

    void hold_pos_set(classCHARACTER *pCom);
};

void classCHARACTER::hold_pos_set(classCHARACTER *pCom)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR ofs;

    mpMotion_spline->move_sub_get(ofs, 0);
    ofs[1] = 0.0f;
    Vu0_make_matrix_Y(mat, mAng_y);
    sceVu0ApplyMatrix(ofs, mat, ofs);
    sceVu0AddVector(mHold_ofs, mHold_ofs, ofs);

    pCom->mpMotion_spline->move_sub_get(ofs, 0);
    ofs[1] = 0.0f;
    Vu0_make_matrix_Y(mat, pCom->mAng_y);
    sceVu0ApplyMatrix(ofs, mat, ofs);
    sceVu0SubVector(mHold_ofs, mHold_ofs, ofs);

    sceVu0AddVector(mPos, pCom->mPos, mHold_ofs);
    sceVu0CopyVector(mOld_pos, pCom->mPos);
    mAdj_scr.prepare();
}

#endif
