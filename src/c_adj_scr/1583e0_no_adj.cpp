// Recovered from c_adj_scr.cpp: no_adj at 0x1583e0, 232 bytes.
// parent pointer cached in a local before the vector copy

#ifndef RECOVERED_NO_ADJ_CPP
#define RECOVERED_NO_ADJ_CPP

#include "include/vu0.h"

struct ADJ_SCR_FORM_WORK {
    char flag; // +0x0
    unsigned char _pad_1[31];
    sceVu0FVECTOR pos; // +0x20
    unsigned char _pad_30[16];
    sceVu0FVECTOR ofs; // +0x40
};

struct ADJ_SCR_PARENT {
    unsigned char m0;
    unsigned char type; // +0x1
    unsigned char _pad_2[176];
    short rot_y; // +0xb2
};

extern "C" void Vu0_make_matrix_Y(sceVu0FMATRIX m, short rot);

class classADJ_SCR {
public:
    unsigned char _pad_0[4];
    ADJ_SCR_PARENT * mpParent; // +0x4
    float * mpPoint0; // +0x8
    unsigned char _pad_c[8];
    int mForm_work_num; // +0x14
    unsigned char _pad_18[4];
    ADJ_SCR_FORM_WORK * mpForm_work; // +0x1c
    void no_adj(void);
};

void classADJ_SCR::no_adj(void)
{
    ADJ_SCR_FORM_WORK * pWork;
    sceVu0FVECTOR ofs_vec;
    int i;

    pWork = mpForm_work;
    if (pWork == 0) return;
    for (i = 0; i < mForm_work_num; i++, pWork++) {
        if (pWork->flag == 0) continue;
        ADJ_SCR_PARENT * pParent = mpParent;
        sceVu0CopyVector(ofs_vec, pWork->ofs);
        if (pParent != 0) {
            switch (pParent->type) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 8:
                {
                    sceVu0FMATRIX mat;
                    Vu0_make_matrix_Y(mat, pParent->rot_y);
                    sceVu0ApplyMatrix(ofs_vec, mat, pWork->ofs);
                }
                break;
            }
        }
        sceVu0AddVector(pWork->pos, mpPoint0, ofs_vec);
    }
}

#endif
