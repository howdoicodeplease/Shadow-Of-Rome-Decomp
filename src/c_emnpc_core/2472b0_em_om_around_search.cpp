// Recovered from c_emnpc_core.cpp: em_om_around_search at 0x2472b0, 392 bytes.
// em_useful_weapon_search template

#ifndef RECOVERED_EM_OM_AROUND_SEARCH_CPP
#define RECOVERED_EM_OM_AROUND_SEARCH_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::em_om_around_search at 0x2472b0, 392 bytes.

#include "include/vu0.h"

class classOM {
public:
    unsigned char mFlag;                // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                        // +0x382
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classOM *pWork;
};

class classWORLD_MAP {
public:
    int route_area_num_get(int);
    int world_route_area_get(int, float *, int);
};

class classEMNPC_CORE;
typedef int (*OM_SEARCH_FUNC)(classEMNPC_CORE *, classOM *, unsigned long);

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                 // +0x90

    classOM *em_om_around_search(float sight_rad, int search_opt, unsigned long search_arg);
};

extern classWORLD_MAP DAT_00526f20;
extern WORK_MAN_LIST *DAT_004e6a00;
extern OM_SEARCH_FUNC DAT_00458fd0[];

float Vu0_distance(float *, float *);

classOM *classEMNPC_CORE::em_om_around_search(float sight_rad, int search_opt, unsigned long search_arg)
{
    WORK_MAN_LIST *pList;
    classOM *pOm;
    classOM *pTg;
    float om_dist;
    float dd;
    int on_route_flag;

    om_dist = 3.4028235e+38f;
    pTg = 0;
    on_route_flag = 0;
    if (!DAT_00526f20.route_area_num_get(-1)) {
        on_route_flag = 1;
    }
    for (pList = DAT_004e6a00; pList; pList = pList->next) {
        pOm = pList->pWork;
        if (!(pOm->mFlag & 4) || (pOm->mFlag & 8) || pOm->mLife < 0) {
            continue;
        }
        if (!DAT_00458fd0[search_opt](this, pOm, search_arg)) {
            continue;
        }
        dd = Vu0_distance(mPos, pOm->mPos);
        if (sight_rad > 0.0f && !(dd < sight_rad)) {
            continue;
        }
        if (!on_route_flag && DAT_00526f20.world_route_area_get(-1, pOm->mPos, 1) < 0) {
            continue;
        }
        if (dd < om_dist) {
            pTg = pOm;
            om_dist = dd;
        }
    }
    return pTg;
}

#endif
