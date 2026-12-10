// Recovered from om46.cpp: om46_item_wait at 0x313500, 376 bytes.
// inline_miner clean C

#ifndef RECOVERED_OM46_ITEM_WAIT_CPP
#define RECOVERED_OM46_ITEM_WAIT_CPP

// om46_item_wait at 0x313500 (om46.cpp), rewritten from the kit.

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classOM {
public:
    unsigned char mFlag;  // +0x0
    unsigned char _pad_1[0x14 - 1];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    sceVu0FVECTOR mPos;   // +0x90
    unsigned char _pad_a0[0x240 - 0xa0];
    sceVu0FVECTOR mSpd;   // +0x240
    unsigned char _pad_250[0x5a0 - 0x250];
    unsigned char m5a0;   // +0x5a0
    unsigned char m5a1;   // +0x5a1
};

extern int DAT_004c8a60;
extern unsigned int DAT_005524c4[];

extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);

void om46_item_wait(classOM *pOm)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR height;

    sceVu0CopyVector(pos, pOm->mPos);
    pos[1] += 10.0f;
    if ((pOm->m5a1 & 1) && (pOm->m5a0 & 3)) {
        if (pOm->mFree0) {
            DAT_005524c4[(unsigned int)pOm->mFree0 >> 5] |= 1 << (pOm->mFree0 & 0x1f);
        }
        pOm->mFlag |= 0x10;
        pOm->mRno0 = 2;
        pOm->mRno1 = 1;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else if (Adj_scr_floor_height_check((classADJ_SCR_MAN *)&DAT_004c8a60, pos, height, norm)) {
        if (10.0f + height[1] < pOm->mPos[1]) {
            Vu0SetVectorXYZ1(pOm->mSpd, 0.0f, 0.0f, 0.0f);
            pOm->mSpd[3] = 0.0f;
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 1;
            pOm->mRno3 = 0;
        } else {
            pOm->mPos[1] = height[1];
        }
    }
}

#endif
