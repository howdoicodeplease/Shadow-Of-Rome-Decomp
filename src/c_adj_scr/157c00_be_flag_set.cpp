// Recovered from c_adj_scr.cpp: be_flag_set at 0x157c00, 252 bytes.
// rising-edge flag; same switch shape as no_adj

#ifndef RECOVERED_BE_FLAG_SET_CPP
#define RECOVERED_BE_FLAG_SET_CPP

#include "include/vu0.h"

struct ADJ_SCR_FORM_WORK {
    char flag; // +0x0
    char old_flag; // +0x1
    unsigned char _pad_2[46];
    sceVu0FVECTOR pos; // +0x30
    sceVu0FVECTOR ofs; // +0x40
};

struct ADJ_SCR_PARENT {
    unsigned char m0;
    unsigned char type; // +0x1
    unsigned char _pad_2[176];
    short rot_y; // +0xb2
};

void Vu0_make_matrix_Y(sceVu0FMATRIX m, short rot);

class classADJ_SCR {
public:
    unsigned char _pad_0[4];
    ADJ_SCR_PARENT * mpParent; // +0x4
    float * mpPoint0; // +0x8
    unsigned char _pad_c[12];
    int mForm_entry_num; // +0x18
    ADJ_SCR_FORM_WORK * mpForm_work; // +0x1c
    void be_flag_set(int no, int flag);
};

void classADJ_SCR::be_flag_set(int no, int flag)
{
    ADJ_SCR_FORM_WORK * pWork;
    sceVu0FVECTOR ofs_vec;

    pWork = &mpForm_work[no];
    if (mpForm_work == 0) return;
    if (no >= mForm_entry_num) return;
    pWork->old_flag = pWork->flag;
    pWork->flag = flag;
    if (pWork->flag & ~pWork->old_flag) {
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
