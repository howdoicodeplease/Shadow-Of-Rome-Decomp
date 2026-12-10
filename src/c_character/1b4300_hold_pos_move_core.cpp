// Recovered from c_character.cpp: hold_pos_move_core at 0x1b4300, 340 bytes.

// Recovered from c_character.cpp: classCHARACTER::hold_pos_move_core at 0x1b4300, 340 bytes.
// Moves the character a fraction cnt/div of the way toward a point held at
// offset ofs from pBase (rotated by dir when dir_calc is set), on the axes
// selected by mask, then records the base's old position for the adjuster.

#ifndef RECOVERED_HOLD_POS_MOVE_CORE_CPP
#define RECOVERED_HOLD_POS_MOVE_CORE_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x410];
    sceVu0FVECTOR mOld_pos;         // +0x4b0
};

class classADJ_OBJ {
public:
    void old_set(int no, float *pos);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition;       // +0x28
    unsigned char _pad_30[0x60];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1e0];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x247];
    signed char mJump_flag;         // +0x4c8

    void hold_pos_move_core(classOBJ_MODEL *pBase, float *ofs, int dir, int div, int cnt, int mask, unsigned char dir_calc);
};

void Vu0_make_matrix_Y(float (*m)[4], short ang);

void classCHARACTER::hold_pos_move_core(classOBJ_MODEL *pBase, float *ofs, int dir, int div, int cnt, int mask, unsigned char dir_calc)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR ofs0;
    int i;

    if (dir_calc) {
        Vu0_make_matrix_Y(mat, dir);
        sceVu0ApplyMatrix(ofs0, mat, ofs);
    } else {
        sceVu0CopyVector(ofs0, ofs);
    }
    sceVu0AddVector(pos0, pBase->mPos, ofs0);
    sceVu0SubVector(ofs0, pos0, mPos);
    sceVu0ScaleVector(ofs0, ofs0, Vu0IntToFloat(cnt) / Vu0IntToFloat(div));
    ofs0[3] = 0.0f;
    for (i = 0; i < 3; i++) {
        if (mask & (1 << i)) {
            mPos[i] += ofs0[i];
        }
    }
    if (mJump_flag != 1 && (mCondition & 0x80)) {
        mAdj.old_set(0, pBase->mOld_pos);
    }
}

#endif
