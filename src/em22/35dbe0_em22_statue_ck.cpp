// Recovered from em22.cpp: em22_statue_ck at 0x35dbe0, 332 bytes.
// inline_miner clean C

#ifndef RECOVERED_EM22_STATUE_CK_CPP
#define RECOVERED_EM22_STATUE_CK_CPP

// em22_statue_ck at 0x35dbe0 (em22.cpp), rewritten from the kit.

#include "include/vu0.h"

class classWORK_MAN;
class classEMNPC_CORE;

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;          // +0x0
    classEMNPC_CORE *mpWork;        // +0x4
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char pad1[0x382 - 0xa0];
    short mLife;                    // +0x382
};

struct EM22_FREE {
    char pad0[8];
    classEMNPC_CORE *mpStatue;      // +0x8
};

class classEMNPC_EX {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char pad1[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    char pad2[0x9a0 - 0xb4];
    EM22_FREE mFree;                // +0x9a0
};

extern classWORK_MAN DAT_004e69e0;

extern "C" WORK_MAN_LIST *list_search(classWORK_MAN *, unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" float sqrtf(float);

unsigned char em22_statue_ck(classEMNPC_EX *pEm, float dist, short dir)
{
    EM22_FREE *pFree;
    WORK_MAN_LIST *pList;
    classEMNPC_CORE *pEm2;
    float dist1;
    float dist2;
    short dir2;

    pFree = &pEm->mFree;
    pList = 0;
    pFree->mpStatue = 0;
    do {
        pList = list_search(&DAT_004e69e0, 2, 15, 0, pList);
        if (pList) {
            pEm2 = pList->mpWork;
            pList = pList->mpNext;
            dist1 = pEm->mPos[1] - pEm2->mPos[1];
            dist1 = (dist1 < 0.0f) ? -dist1 : dist1;
            if (pEm2->mLife > 0 && dist1 < 50.0f) {
                dir2 = Dir_get(pEm->mPos[0], pEm->mPos[2], pEm2->mPos[0], pEm2->mPos[2]);
                if (!Dir_ck(pEm->mDir_y, dir2, dir)) {
                    dist2 = sqrtf((pEm2->mPos[0] - pEm->mPos[0]) * (pEm2->mPos[0] - pEm->mPos[0])
                                  + (pEm2->mPos[2] - pEm->mPos[2]) * (pEm2->mPos[2] - pEm->mPos[2]));
                    if (dist2 < dist) {
                        pFree->mpStatue = pEm2;
                        dist = dist2;
                    }
                }
            }
        }
    } while (pList);
    return pFree->mpStatue != 0;
}

#endif
