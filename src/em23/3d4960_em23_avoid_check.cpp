// Recovered from em23.cpp: em23_avoid_check at 0x3d4960, 472 bytes.
// shared case labels listed in reverse compare order

// em23_avoid_check at 0x3d4960, 472 bytes.

#ifndef RECOVERED_EM23_AVOID_CHECK_CPP
#define RECOVERED_EM23_AVOID_CHECK_CPP

#include "include/vu0.h"

class classWORK_MAN;

struct EM23_WEP {
    unsigned char _pad_0[2];
    unsigned char mId;
};

class classPLAYER {
public:
    unsigned char _pad_0[0x51c];
    EM23_WEP *mpWeapon[1];
    unsigned char _pad_520[0x620 - 0x520];
    signed char m620;
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;
};

struct EM23_LIST_W {
    unsigned char mFlag;
    unsigned char _pad_1[0x8f];
    float mPos[4];
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char m397;
    unsigned char _pad_398[0x4f0 - 0x398];
    unsigned long m4f0;
};

struct EM23_LIST {
    EM23_LIST *pNext;
    EM23_LIST_W *pObj;
};

struct EM23_SHARE {
    unsigned char _pad_0[0x10];
    float mDist;
    unsigned char _pad_14[0x20 - 0x14];
    short m20;
};

extern EM23_SHARE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern EM23_LIST *DAT_004e69f0;
extern float DAT_004547c0[];
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);

int em23_avoid_check(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    float range;
    EM23_LIST *pList;
    EM23_LIST_W *pW;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (pPl->mpWeapon[0]) {
        range = DAT_004547c0[pPl->mpWeapon[0]->mId] + 50.0f;
    } else {
        range = 270.0f;
    }
    if (DAT_004b1fe4->m20 != 0 && DAT_004b1fe4->mDist < range) {
        if (pPl->m620 == 15) {
            return 4;
        }
        if (RAND_STEP() % 100 < 90) {
            return 1;
        }
    }
    for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
        pW = pList->pObj;
        if (pW->mFlag & 8) {
            continue;
        }
        switch (pW->m397) {
        case 10:
        case 6:
            if (em_sight_check(pEm, pEm->mPos, pEm->mDir_y, pW->mPos, 450.0f, 0x200, 0x200, 0, 0)) {
                switch (pW->m4f0 & 0x7000) {
                case 0x2000:
                    return 3;
                case 0x3000:
                    return 2;
                default:
                    return 1;
                }
            }
            break;
        }
    }
    return 0;
}

#endif
