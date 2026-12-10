// Recovered from emf2.cpp: emf2_avoid_check at 0x37ecf0, 324 bytes.
// emf2_avoid_check (sibling of em23_avoid_check)

#ifndef RECOVERED_EMF2_AVOID_CHECK_CPP
#define RECOVERED_EMF2_AVOID_CHECK_CPP

// emf2_avoid_check  0x37ecf0  (324 bytes)
// Emf2: returns 1 when the player's attack is in range or a thrown weapon
// (mode 6 or 10) is in sight, so the enemy should avoid.

#include "include/vu0.h"

class classWORK_MAN;

struct WEP_INFO {
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
};

class classPLAYER {
public:
    unsigned char _pad_0[0x51c];
    WEP_INFO *mpWeapon[1];          // +0x51c
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
};

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x8f];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char mMode;              // +0x397
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classWEAPON *pObj;
};

struct ATTACK_SHARE {
    unsigned char _pad_0[0xe];
    unsigned short mOn;             // +0xe
    float mDist;                    // +0x10
};

extern ATTACK_SHARE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern WORK_MAN_LIST *DAT_004e69f0;
extern float DAT_004547c0[];

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);

int emf2_avoid_check(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    classWEAPON *pWep;
    WORK_MAN_LIST *pList;
    float range;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (pPl->mpWeapon[0]) {
        range = DAT_004547c0[pPl->mpWeapon[0]->mId] + 50.0f;
    } else {
        range = 350.0f;
    }
    if (DAT_004b1ee8->mOn != 0 && DAT_004b1ee8->mDist < range)
        return 1;
    for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
        pWep = pList->pObj;
        if (pWep->mFlag & 8)
            continue;
        switch (pWep->mMode) {
        case 10:
        case 6:
            if (em_sight_check(pEm, pEm->mPos, pEm->mDir_y, pWep->mPos, 500.0f, 0x200, 0x200, 0, 0))
                return 1;
            break;
        }
    }
    return 0;
}

#endif
