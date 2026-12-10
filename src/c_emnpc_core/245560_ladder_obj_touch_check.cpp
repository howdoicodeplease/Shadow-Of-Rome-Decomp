// Recovered from c_emnpc_core.cpp: ladder_obj_touch_check at 0x245560, 372 bytes.

// ladder_obj_touch_check at 0x245560, 372 bytes.

#ifndef RECOVERED_LADDER_OBJ_TOUCH_CHECK_CPP
#define RECOVERED_LADDER_OBJ_TOUCH_CHECK_CPP

#include "include/vu0.h"

class classADJ_OBJ;
class classCHARACTER;

struct ADJ_OBJ_WORK {
    unsigned char _pad_0[0x10];
    float m10;  // +0x10
    float m14;  // +0x14
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long long m20; // +0x20
    unsigned long long m28; // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float m90[4];           // +0x90
    unsigned char _pad_a0[0x280 - 0xa0];
    unsigned char m280[1];  // +0x280

    int ladder_obj_touch_check(classCHARACTER * pTarget, float ofs);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long long m20; // +0x20
    unsigned long long m28; // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float m90[4];           // +0x90
    unsigned char _pad_a0[0x280 - 0xa0];
    unsigned char m280[1];  // +0x280
};

extern "C" ADJ_OBJ_WORK * work_adr_get(classADJ_OBJ *, int);
extern "C" float sqrtf(float);

int classEMNPC_CORE::ladder_obj_touch_check(classCHARACTER * pTarget, float ofs)
{
    if (pTarget == 0) {
        return 0;
    }
    if (((m20 | m28) & 0x20) == 0 ||
        ((pTarget->m20 | pTarget->m28) & 0x20) == 0) {
        return 0;
    }

    ADJ_OBJ_WORK * pMyObj =
        work_adr_get((classADJ_OBJ *)((char *)this + 0x280), 0);
    ADJ_OBJ_WORK * pTgObj =
        work_adr_get((classADJ_OBJ *)((char *)pTarget + 0x280), 0);
    if (pMyObj == 0 || pTgObj == 0) {
        return 0;
    }

    float dz = m90[2] - pTarget->m90[2];
    float dx = m90[0] - pTarget->m90[0];
    float dis = sqrtf(dx * dx + dz * dz);

    if (!(dis < pMyObj->m10 + pTgObj->m10)) {
        return 0;
    }

    float dy = pTarget->m90[1] - m90[1];
    if (dy > 0.0f) {
        if (dy < pMyObj->m14 + ofs) {
            return 1;
        }
    } else {
        if (-dy < pTgObj->m14 + ofs) {
            return -1;
        }
    }
    return 0;
}

#endif
