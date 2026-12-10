// Recovered from c_emnpc_core.cpp: em_om_sight_search at 0x247440, 560 bytes.
// group2: from em_om_around_search plus sight cone

// em_om_sight_search at 0x247440, 560 bytes.

#ifndef RECOVERED_EM_OM_SIGHT_SEARCH_CPP
#define RECOVERED_EM_OM_SIGHT_SEARCH_CPP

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
    unsigned char _pad_a0[0x12];
    short mDir_y;                       // +0xb2

    classOM * em_om_sight_search(float sight_rad, short sight_ang, short sight_ang_x, int search_opt, unsigned long search_arg, int sight_dir);
};

extern classWORLD_MAP DAT_00526f20;
extern WORK_MAN_LIST *DAT_004e6a00;
extern OM_SEARCH_FUNC DAT_00458fd0[];

float Vu0_distance(float *, float *);

int Dir_get_xy(float *, float *, short *, short *);
short Dir_ck(short, short, short);

classOM * classEMNPC_CORE::em_om_sight_search(float sight_rad, short sight_ang, short sight_ang_x, int search_opt, unsigned long search_arg, int sight_dir)
{
    WORK_MAN_LIST * pList;
    classOM * pOm;
    classOM * pTg;
    float om_dist;
    float dd;
    short dir;
    short dir2;
    short ck_ang;
    short ck_ang2;
    int neck_dir;
    int on_route_flag;

    on_route_flag = 0;
    pTg = 0;
    om_dist = 3.4028235e+38f;
    if (sight_dir == -1)
        neck_dir = mDir_y;
    else
        neck_dir = sight_dir;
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
        if (!(dd < sight_rad)) {
            continue;
        }
        Dir_get_xy(mPos, pOm->mPos, &dir2, &dir);
        ck_ang = sight_ang;
        ck_ang2 = sight_ang_x;
        if (dd < 250.0f) {
            ck_ang2 = 1024;
            ck_ang = ck_ang2;
        }
        if (Dir_ck(neck_dir, dir, ck_ang)) {
            continue;
        }
        if (sight_ang_x >= 0 && Dir_ck(0, dir2, ck_ang2)) {
            continue;
        }
        if (!on_route_flag && DAT_00526f20.world_route_area_get(-1, pOm->mPos, 0) < 0) {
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
