// Recovered from em31.cpp: em31_avoid_check at 0x3a42c0, 332 bytes.
// inline_miner clean C

#ifndef RECOVERED_EM31_AVOID_CHECK_CPP
#define RECOVERED_EM31_AVOID_CHECK_CPP

// em31_avoid_check at 0x3a42c0 (em31.cpp), rewritten from the kit.

#include "include/vu0.h"

class classWORK_MAN;
class classEMNPC_CORE;

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;          // +0x0
    classEMNPC_CORE *mpWork;        // +0x4
};

struct GAME_STATE {
    char pad0[0x10];
    float mTgt_dist;                // +0x10
    char pad1[0x49 - 0x14];
    unsigned char m49;              // +0x49
};

class classWEAPON {
public:
    char pad0[2];
    unsigned char mId;              // +0x2
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    char pad0[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad3[0x397 - 0xb4];
    signed char mType;              // +0x397
};

class classPLAYER {
public:
    char pad0[0x51c];
    classWEAPON *mpWeapon;          // +0x51c
    char pad1[0x6d8 - 0x520];
    classEMNPC_CORE *mpLockon;      // +0x6d8
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern WORK_MAN_LIST *DAT_004e69f0;
extern float DAT_004547c0[];

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);

int em31_avoid_check(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    float dist;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pWep = pPl->mpWeapon;
    if (pWep) {
        dist = 50.0f + DAT_004547c0[pWep->mId];
    } else {
        dist = 350.0f;
    }
    if (DAT_004b1f4c->m49 && DAT_004b1f4c->mTgt_dist < dist && pPl->mpLockon == pEm) {
        return 1;
    }
    for (pList = DAT_004e69f0; pList; pList = pList->mpNext) {
        classEMNPC_CORE *p = pList->mpWork;
        if (p->mFlag & 8) {
            continue;
        }
        switch (p->mType) {
        case 10:
        case 6:
            if (em_sight_check(pEm, pEm->mPos, pEm->mB2, p->mPos, 600.0f, 512, 512, 0, 0)) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

#endif
