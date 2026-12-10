// Recovered from ctrl29.cpp: Kill_floor_set at 0x3d1af0, 176 bytes.
// libvu0 TransMatrix via include/vu0.h

#ifndef RECOVERED_KILL_FLOOR_SET_CPP
#define RECOVERED_KILL_FLOOR_SET_CPP

#include "include/vu0.h"

struct CTRL29_FREE {
    sceVu0FMATRIX mat;
    sceVu0FVECTOR rad;
};

class classCTRL {
public:
    unsigned char _pad_0[0x18];
    unsigned char spike_flag;
    unsigned char _pad_19[0x3a4 - 0x19];
    CTRL29_FREE* pFree;
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;
void Vu0_make_matrix_Y(float (*m)[4], short rot);

classCTRL* Kill_floor_set(float* pos, float* rad, int spike_flag)
{
    classCTRL* pCtrl;
    CTRL29_FREE* pFree;
    pCtrl = (classCTRL*)Work_man.malloc(12, 41, 0, 0);
    if (pCtrl == 0) {
        return 0;
    }
    pFree = pCtrl->pFree;
    Vu0_make_matrix_Y(pFree->mat, 0);
    sceVu0TransMatrix(pFree->mat, pFree->mat, pos);
    sceVu0CopyVector(pFree->rad, rad);
    pCtrl->spike_flag = spike_flag;
    return pCtrl;
}

#endif
