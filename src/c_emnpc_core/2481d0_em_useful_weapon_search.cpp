// Recovered from c_emnpc_core.cpp: em_useful_weapon_search at 0x2481d0, 620 bytes.
// em_useful_weapon_search: continue chain, nearest-or-first at the end

#ifndef RECOVERED_EM_USEFUL_WEAPON_SEARCH_CPP
#define RECOVERED_EM_USEFUL_WEAPON_SEARCH_CPP

// classEMNPC_CORE::em_useful_weapon_search (0x2481d0): looks for a weapon
// lying within dist that this enemy can pick up and that is of a kind
// term_flag asks for (bits 0-2), reachable on the route map, and (bit 3)
// not for a hand that is already full. Bit 4 asks for the nearest one,
// otherwise the first found is returned.

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char mFlag;                // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char mHold;                  // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;                // +0x4e8
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classWEAPON *pWork;
};

class classWORLD_MAP {
public:
    int route_area_num_get(int);
    int world_route_area_get(int, float *, int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x51c - 0xa0];
    classWEAPON *mpWeapon[2];           // +0x51c

    int weapon_equip_able_check(classWEAPON *);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    int weapon_equip_check_by_parts(classWEAPON *);
    classWEAPON *em_useful_weapon_search(float, int);
};

extern classWORLD_MAP DAT_00526f20;
extern WORK_MAN_LIST *DAT_004e69f0;

float Vu0_distance(float *, float *);

classWEAPON *classEMNPC_CORE::em_useful_weapon_search(float dist, int term_flag)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    classWEAPON *pTg;
    float wep_dist;
    float dd;
    unsigned long equip;
    unsigned int hold_flag;
    unsigned int cancel;
    int on_route_flag;

    wep_dist = 3.4028235e+38f;
    pTg = 0;
    on_route_flag = 0;
    if (!DAT_00526f20.route_area_num_get(-1)) {
        on_route_flag = 1;
    }
    for (pList = DAT_004e69f0; pList; pList = pList->next) {
        pWep = pList->pWork;
        if (!(pWep->mFlag & 4) || pWep->mHold) {
            continue;
        }
        if (!weapon_equip_able_check(pWep)) {
            continue;
        }
        dd = Vu0_distance(mPos, pWep->mPos);
        if (!(dd < dist)) {
            continue;
        }
        if (!on_route_flag && DAT_00526f20.world_route_area_get(-1, pWep->mPos, 0) < 0) {
            continue;
        }
        equip = pWep->mAttr;
        if (!((equip & 0x1000000) && (term_flag & 1)) && !((equip & 0x20000000) && (term_flag & 2)) &&
            !((equip & 0x40000000) && (term_flag & 4))) {
            continue;
        }
        cancel = 0;
        if (!weapon_equip_check_by_parts(pWep)) {
            cancel = 1;
        }
        if (cancel) {
            continue;
        }
        hold_flag = 0;
        if ((equip & 1) && mpWeapon[0]) {
            hold_flag = 1;
        }
        if ((equip & 2) && mpWeapon[1]) {
            hold_flag = 1;
        }
        if ((term_flag & 8) && hold_flag) {
            continue;
        }
        if (term_flag & 0x10) {
            if (dd < wep_dist) {
                pTg = pWep;
                wep_dist = dd;
            }
        } else {
            return pWep;
        }
    }
    return pTg;
}

#endif
