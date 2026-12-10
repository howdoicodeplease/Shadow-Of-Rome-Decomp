// Recovered from c_adj_scr.cpp: prepare at 0x158510, 152 bytes.
// first copy Vu0CopyVector, second Vu0CopyVectorMove (retail's move before lq)

#ifndef RECOVERED_PREPARE_CPP
#define RECOVERED_PREPARE_CPP

#include "include/vu0.h"

struct ADJ_SCR_FORM_WORK {
    signed char m0;
    signed char m1;
    unsigned char _pad_2[0x20 - 2];
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    unsigned char _pad_40[0x50 - 0x40];
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0xb2];
    short mB2;
};

class classADJ_SCR {
public:
    unsigned char _pad_0[4];
    classOBJ_MODEL* m4;
    float* m8;
    unsigned char _pad_c[0x10 - 0xc];
    short m10;
    unsigned char _pad_12[0x14 - 0x12];
    int m14;
    int m18;
    ADJ_SCR_FORM_WORK* m1c;
    void prepare();
};

void classADJ_SCR::prepare()
{
    ADJ_SCR_FORM_WORK* pWork = m1c;
    int i;
    if (pWork == 0) {
        return;
    }
    if (m4) {
        m10 = m4->mB2 & 0xfff;
    }
    else {
        m10 = 0;
    }
    for (i = 0; i < m14; i++) {
        if (pWork->m0 == 0) {
            Vu0CopyVector(pWork->m20, m8);
        }
        Vu0CopyVectorMove(pWork->m30, pWork->m20);
        pWork->m1 = pWork->m0;
        pWork++;
    }
}

#endif
