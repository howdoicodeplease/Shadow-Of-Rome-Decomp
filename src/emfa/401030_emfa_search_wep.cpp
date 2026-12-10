// Recovered from emfa.cpp: emfa_search_wep at 0x401030, 640 bytes.
// emfa weapon search

#ifndef RECOVERED_EMFA_SEARCH_WEP_CPP
#define RECOVERED_EMFA_SEARCH_WEP_CPP

// Recovered from emfa.cpp: emfa_search_wep at 0x401030, 640 bytes.
// Finds the nearest weapon within dist that an emfa can pick up. Weapon
// types 3 and 4 (two-handed already held) never search. Each candidate in
// the weapon work list must be active, lying free, equippable and of the
// kind flag 0x1000000. With a one-handed weapon held, another weapon of
// the same hand class is skipped; with nothing held a left-hand class is
// skipped when the left hand is busy. A weapon that is closer to the
// target than to the emfa is also skipped.

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classCHARACTER;

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    char pad1[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    char padA0[0x397 - 0xa0];
    signed char mHold;              // +0x397
    char pad398[0x4e8 - 0x398];
    unsigned long mEquip;           // +0x4e8
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;          // +0x0
    classWEAPON *mpWork;            // +0x4
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char padA0[0x514 - 0xa0];
    classEMNPC_CORE *mpTgt;         // +0x514
    char pad518[0x520 - 0x518];
    classWEAPON *mpWep_lh;          // +0x520
};

extern WORK_MAN_LIST *DAT_004e69f0;

int weapon_equip_able_check(classCHARACTER *pChr, classWEAPON *pWep);
float Vu0_distance(float *v0, float *v1);
int weapon_equip_check_by_parts(classEMNPC_CORE *pEm, classWEAPON *pWep);

static inline float dist_xz(float *a, float *b)
{
    return sqrtf((a[0] - b[0]) * (a[0] - b[0]) + (a[2] - b[2]) * (a[2] - b[2]));
}

classWEAPON *emfa_search_wep(classEMNPC_CORE *pEm, float dist, unsigned char type)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    classWEAPON *pTg;
    float wep_dist;
    float tg_dist;
    float dd;
    unsigned long equip;
    unsigned int cancel;
    unsigned char search_mode;

    pTg = 0;
    wep_dist = 3.4028235e38f;
    switch (type) {
    case 0:
        search_mode = 0;
        break;
    case 1:
        search_mode = 1;
        break;
    case 2:
        search_mode = 2;
        break;
    case 4:
    case 3:
        return 0;
    }
    for (pList = DAT_004e69f0; pList; pList = pList->mpNext) {
        pWep = pList->mpWork;
        if (!(pWep->mFlag & 4)) {
            continue;
        }
        if (pWep->mHold != 0) {
            continue;
        }
        if (!weapon_equip_able_check((classCHARACTER *)pEm, pWep)) {
            continue;
        }
        dd = Vu0_distance(pEm->mPos, pWep->mPos);
        if (!(dd < dist)) {
            continue;
        }
        equip = pWep->mEquip;
        if (!(equip & 0x1000000)) {
            continue;
        }
        cancel = 0;
        switch (search_mode) {
        case 1:
            if ((equip & 3) == 2) {
                cancel = 1;
            }
            break;
        case 2:
            switch (equip & 3) {
            case 2:
                if (pEm->mpWep_lh) {
                    cancel = 1;
                }
                break;
            case 1:
                cancel = 1;
                break;
            }
            break;
        }
        if (!cancel) {
            if (!weapon_equip_check_by_parts(pEm, pWep)) {
                cancel = 1;
            }
        }
        if (cancel) {
            continue;
        }
        if (!(dd < wep_dist)) {
            continue;
        }
        if (pEm->mpTgt) {
            tg_dist = dist_xz(pWep->mPos, pEm->mPos);
            tg_dist -= dist_xz(pWep->mPos, pEm->mpTgt->mPos);
            if (!(tg_dist <= 0.0f)) {
                cancel = 1;
            }
        }
        if (!cancel) {
            pTg = pWep;
            wep_dist = dd;
        }
    }
    return pTg;
}

#endif
