// Recovered from c_adj_scr.cpp: offset_calc at 0x157da0, 156 bytes.
// switch cases listed 0,1,2,4,8 give retail's 8,4,2,1,0 compare order

#ifndef RECOVERED_OFFSET_CALC_CPP
#define RECOVERED_OFFSET_CALC_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char _pad_2[0xb2 - 2];
    short mB2;
};

class classADJ_SCR {
public:
    unsigned char _pad_0[4];
    classOBJ_MODEL* m4;
    void offset_calc(float* add_ofs, float* set_ofs);
};

void Vu0_make_matrix_Y(float (*m)[4], short rot);

void classADJ_SCR::offset_calc(float* add_ofs, float* set_ofs)
{
    classOBJ_MODEL* pObj = m4;
    sceVu0FMATRIX m;
    sceVu0CopyVector(add_ofs, set_ofs);
    if (pObj == 0) {
        return;
    }
    switch (pObj->m1) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 8:
        Vu0_make_matrix_Y(m, pObj->mB2);
        sceVu0ApplyMatrix(add_ofs, m, set_ofs);
        break;
    }
}

#endif
