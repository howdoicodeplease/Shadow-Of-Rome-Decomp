// Recovered from c_adj_scr.cpp: work_entry at 0x157920, 152 bytes.
// position copies use sceVu0CopyVector

#ifndef RECOVERED_WORK_ENTRY_CPP
#define RECOVERED_WORK_ENTRY_CPP

#include "include/vu0.h"

struct ADJ_SCR_FORM_WORK {
    unsigned char m0;
    unsigned char _pad_1;
    unsigned char m2;
    unsigned char _pad_3[0x10 - 3];
    float rad;
    float upper;
    float lower;
    unsigned char _pad_1c[0x20 - 0x1c];
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    float ofs[4];
};

class classADJ_SCR_CYLINDER {
public:
    unsigned char _pad_0[8];
    float* m8;
    unsigned char _pad_c[0x14 - 0xc];
    int max;
    int num;
    ADJ_SCR_FORM_WORK* work;
    ADJ_SCR_FORM_WORK* work_entry(float rad, float upper, float lower, float ofs_x,
                                  float ofs_y, float ofs_z, int flag);
};

ADJ_SCR_FORM_WORK* classADJ_SCR_CYLINDER::work_entry(float rad, float upper, float lower,
                                                     float ofs_x, float ofs_y, float ofs_z,
                                                     int flag)
{
    ADJ_SCR_FORM_WORK* pWork;
    if (num >= max || work == 0) {
        return 0;
    }
    pWork = &work[num];
    pWork->m0 = 1;
    pWork->m2 = flag;
    pWork->rad = rad;
    pWork->upper = upper;
    pWork->lower = lower;
    pWork->ofs[0] = ofs_x;
    pWork->ofs[1] = ofs_y;
    pWork->ofs[2] = ofs_z;
    pWork->ofs[3] = 0.0f;
    sceVu0CopyVector(pWork->m20, m8);
    sceVu0CopyVector(pWork->m30, pWork->m20);
    num++;
    return pWork;
}

#endif
