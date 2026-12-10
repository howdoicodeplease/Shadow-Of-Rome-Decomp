// Recovered from c_adj_scr.cpp: init_direct at 0x154ee0, 116 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_INIT_DIRECT_CPP
#define RECOVERED_INIT_DIRECT_CPP

#include "include/vu0.h"
class classADJ_SCR_MAN;
class classADJ_SCR_LINE {
public:
    classADJ_SCR_MAN* pManager; void* pParent; float* pPos0; float* pPos1;
    char pad[32]; sceVu0FVECTOR pos0; sceVu0FVECTOR pos1; sceVu0FVECTOR vec; unsigned char flag;
    void init_direct(classADJ_SCR_MAN* pManager, float* pos0, float upper, float lower, void* pParent);
};
void classADJ_SCR_LINE::init_direct(classADJ_SCR_MAN* pManager, float* pos0, float upper, float lower, void* pParent)
{
    this->pManager = pManager;
    sceVu0CopyVector(this->pos0, pos0);
    sceVu0CopyVector(this->pos1, pos0);
    this->pos0[1] += upper;
    this->pos1[1] += lower;
    flag = 1;
    pPos0 = this->pos0;
    pPos1 = this->pos1;
    this->pParent = pParent;
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 0.0f;
}

#endif
