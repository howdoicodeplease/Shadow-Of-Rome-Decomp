// Recovered from c_adj_obj.cpp: old_set at 0x171ad0, 72 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_OLD_SET_CPP
#define RECOVERED_OLD_SET_CPP

#include "include/vu0.h"
struct ADJ_OBJ_WORK { char pad[80]; sceVu0FVECTOR old; char pad3[160-96]; };
class classADJ_OBJ { public: signed char num; char pad[3]; ADJ_OBJ_WORK* pWork_tbl; void old_set(int no, float* old); };
void classADJ_OBJ::old_set(int no, float* old)
{
    ADJ_OBJ_WORK* pWork = &pWork_tbl[no];
    if (pWork_tbl != 0 && no < num) {
        sceVu0CopyVector(pWork->old, old);
        pWork->old[3] = 1.0f;
    }
}

#endif
