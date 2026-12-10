// Recovered from ctrl2f.cpp: Sand_trap_set at 0x3e03a0, 124 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_SAND_TRAP_SET_CPP
#define RECOVERED_SAND_TRAP_SET_CPP

#include "include/vu0.h"
class classCTRL { public: char pad[144]; sceVu0FVECTOR pos; char pad2[608-160]; float height; char pad3[4]; float spd; };
class classWORK_MAN { public: void* malloc(unsigned int, unsigned int, unsigned int, unsigned int); };
extern classWORK_MAN Work_man;
classCTRL* Sand_trap_set(float* pos, float spd)
{
    classCTRL* pCtrl = (classCTRL*)Work_man.malloc(12, 47, 0, 0);
    if (pCtrl == 0) return 0;
    sceVu0CopyVector(pCtrl->pos, pos);
    pCtrl->pos[3] = 0.0f;
    pCtrl->height = pos[3];
    pCtrl->spd = spd;
    return pCtrl;
}

#endif
