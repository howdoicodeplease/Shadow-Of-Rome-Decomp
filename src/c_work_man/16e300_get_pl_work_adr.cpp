// Recovered from c_work_man.cpp: get_pl_work_adr at 0x16e300, 252 bytes.
// group1 clean C

#ifndef RECOVERED_GET_PL_WORK_ADR_CPP
#define RECOVERED_GET_PL_WORK_ADR_CPP

// Recovered from c_work_man.cpp: classWORK_MAN::get_pl_work_adr at 0x16e300, 252 bytes.
// Player lookup: mode 0..3 returns the active player with that number;
// mode -1 returns the active player nearest to pPos.

#include "include/vu0.h"

class classPLAYER {
public:
    unsigned char mActive;          // +0x00
    unsigned char _pad_1[0xc - 0x1];
    unsigned char mPl_no;           // +0x0c
    unsigned char _pad_d[0x90 - 0xd];
    sceVu0FVECTOR mPos;             // +0x90
};

struct WORK_LINK {
    WORK_LINK *mpNext;              // +0x0
    classPLAYER *mpWork;            // +0x4
};

float Vu0_distance(float *, float *);

class classWORK_MAN {
public:
    WORK_LINK *mpPl_top;            // +0x0
    classPLAYER *get_pl_work_adr(int mode, float (*pPos)[4]);
};

classPLAYER *classWORK_MAN::get_pl_work_adr(int mode, float (*pPos)[4])
{
    WORK_LINK *pLink;
    classPLAYER *pPl;
    classPLAYER *pNear = 0;
    float min = 3.4028235e+38f;
    float dist;

    for (pLink = mpPl_top; pLink != 0; pLink = pLink->mpNext) {
        pPl = pLink->mpWork;
        if (pPl->mActive == 0) {
            continue;
        }
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (mode == pPl->mPl_no) {
                return pPl;
            }
            break;
        case -1:
            dist = Vu0_distance(pPl->mPos, (float *)pPos);
            if (dist < min) {
                min = dist;
                pNear = pPl;
            }
            break;
        }
    }
    return pNear;
}

#endif
