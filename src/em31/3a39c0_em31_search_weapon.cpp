// Recovered from em31.cpp: em31_search_weapon at 0x3a39c0, 304 bytes.
// big10 clean C

// Recovered from em31.cpp: em31_search_weapon at 0x3a39c0, 304 bytes.
// em31 looks for a weapon to pick up: among the live work objects of id 208
// or 209 that lie on the ground (state 0 or 10) it counts them, and returns
// the nearest one within 600 units that it can reach without an obstacle.

#ifndef RECOVERED_EM31_SEARCH_WEAPON_CPP
#define RECOVERED_EM31_SEARCH_WEAPON_CPP

struct GAME_STATE {
    unsigned char pad0[0x50];
    unsigned char m50;              // +0x50
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char pad0[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char pad1[0x397 - 0xa0];
    signed char m397;               // +0x397
};

struct WORK_LIST {
    WORK_LIST *pNext;
    classEMNPC_CORE *pObj;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern WORK_LIST *DAT_004e69f0;

extern "C" float Vu0_distance(float *, float *);
extern "C" int Obstruct_check(classEMNPC_CORE *, float *, float *, unsigned int);

classEMNPC_CORE *em31_search_weapon(classEMNPC_CORE *pEm)
{
    WORK_LIST *pList;
    classEMNPC_CORE *pWep;
    classEMNPC_CORE *pNear = 0;
    float dist;
    float min;

    DAT_004b1f4c->m50 = 0;
    min = 100000.0f;
    for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
        pWep = pList->pObj;
        if (pWep->mFlag & 8) {
            continue;
        }
        if (pWep->mId != 208 && pWep->mId != 209) {
            continue;
        }
        if (pWep->m397 != 0 && pWep->m397 != 10) {
            continue;
        }
        DAT_004b1f4c->m50++;
        if ((dist = Vu0_distance(pWep->mPos, pEm->mPos)) < 600.0f) {
            if (!Obstruct_check(pEm, pWep->mPos, pEm->mPos, 7) && dist < min) {
                min = dist;
                pNear = pWep;
            }
        }
    }
    return pNear;
}

#endif
