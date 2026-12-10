// Recovered from em22.cpp: em22_get_info at 0x35e950, 284 bytes.
// group 2 match; defsym resolved by group 1

// Recovered from em22.cpp: em22_get_info at 0x35e950, 284 bytes.
// em22_get_info
// Verified byte-exact. The target flag must be written as result=1 with a
// positive if (mpTarget) { owner check } else result=0; the inverted
// if (!mpTarget) form makes MWCC emit the opposite branch layout.

#ifndef RECOVERED_EM22_GET_INFO_CPP
#define RECOVERED_EM22_GET_INFO_CPP

// Recovered from em22.cpp: em22_get_info at 0x35e950, 284 bytes. Maintains
// the em22 free work's target-distance state. When the target exists, it
// measures the XZ distance, sets the near/mid/far state, records a transition
// out of the near state, and asks pos_location_info_calc to fill the stored
// position/direction outputs. Without a target it marks the state as far.

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x584 - 0xa0];
    void * m584;                   // +0x584
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                   // +0x0c
    short m10;                     // +0x10
    short m12;                     // +0x12
    unsigned char m14;             // +0x14
    unsigned char _pad_15[0x1e - 0x15];
    unsigned char m1e;             // +0x1e
    unsigned char _pad_1f[0x34 - 0x1f];
    unsigned char m34;             // +0x34
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x514 - 0xa0];
    classEMNPC_CORE * mpTarget;    // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    signed char mEmnpc_free[96];   // +0x9a0
};

extern "C" float sqrtf(float);
extern "C" int pos_location_info_calc(classEMNPC_CORE *, float *, float *,
                                      short *, short *);

void em22_get_info(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = (EM22_FREE *)pEm->mEmnpc_free;
    float dist;
    unsigned char result;

    if (pFree->m1e != 0) {
        result = 1;
        if (pEm->mpTarget) {
            if (pEm->mpTarget->m584 != pEm) {
                result = 0;
            }
        } else {
            result = 0;
        }
        if (!result) {
            pFree->m1e = 0;
        }
    }
    if (pEm->mpTarget) {
        dist = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0])
                   + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
        if (!(dist <= 400.0f)) {
            pFree->m14 = 2;
        } else if (!(dist <= 250.0f)) {
            pFree->m14 = 1;
        } else {
            if (pFree->m14 == 1) {
                pFree->m34 = 1;
            }
            pFree->m14 = 0;
        }
        pos_location_info_calc((classEMNPC_CORE *)pEm, pEm->mpTarget->mPos,
                               &pFree->mDist, &pFree->m10, &pFree->m12);
    } else {
        pFree->m14 = 3;
    }
}

#endif
