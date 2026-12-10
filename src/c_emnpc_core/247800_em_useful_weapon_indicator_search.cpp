// Recovered from c_emnpc_core.cpp: em_useful_weapon_indicator_search at 0x247800, 736 bytes.
// gpos is int[4] (stack layout)

// classEMNPC_CORE::em_useful_weapon_indicator_search at 0x247800, 736 bytes.

#ifndef RECOVERED_EM_USEFUL_WEAPON_INDICATOR_SEARCH_CPP
#define RECOVERED_EM_USEFUL_WEAPON_INDICATOR_SEARCH_CPP

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char mFlag;                // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x4e8 - 0xa0];
    unsigned long mAttr;                // +0x4e8
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classWEAPON *pWork;
};

struct WMAP_LOCAL_MAP_INFO;
struct EMPLOT_INDICATE_AREA_WORK;

class classWORLD_MAP {
public:
    int route_area_num_get(int);
    int world_route_area_get(int, float *, int);
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *, int, float *);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *, int, int);
};

class classENEMY_PLOT {
public:
    unsigned char _pad_0[0x1c];
    int m1c;
    EMPLOT_INDICATE_AREA_WORK *indicate_area_check(float *, int);
    EMPLOT_INDICATE_AREA_WORK *indicate_area_check(float *, int, int);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                 // +0x90
    int weapon_equip_check_by_parts(classWEAPON *);
    classWEAPON *em_useful_weapon_indicator_search(int id, int type, unsigned long equip_type, int search_opt, unsigned long search_arg);
};

typedef int (*SEARCH_FUNC)(classEMNPC_CORE *, classWEAPON *, unsigned long);

extern classWORLD_MAP DAT_00526f20;
extern classENEMY_PLOT DAT_00556a10;
extern WORK_MAN_LIST *DAT_004e69f0;
extern SEARCH_FUNC DAT_00458fc0[];

float Vu0_distance(float *, float *);

classWEAPON *classEMNPC_CORE::em_useful_weapon_indicator_search(int id, int type, unsigned long equip_type, int search_opt, unsigned long search_arg)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    classWEAPON *pTg;
    float wep_dist;
    float dd;
    int on_route_flag;
    int flag;
    int my_floor;
    int wep_floor;
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    int gpos[4];

    wep_dist = 3.4028235e+38f;
    my_floor = -1;
    pTg = 0;
    on_route_flag = 0;
    wep_floor = my_floor;
    if (!DAT_00526f20.route_area_num_get(-1)) {
        on_route_flag = 1;
    }
    if (search_opt & 0x80) {
        pLmap_info = DAT_00526f20.local_map_grid_calc(gpos, -1, mPos);
        if (pLmap_info) {
            my_floor = DAT_00526f20.layer_no_get(pLmap_info, gpos[1], 0);
        }
    }
    for (pList = DAT_004e69f0; pList; pList = pList->next) {
        pWep = pList->pWork;
        if (!(pWep->mFlag & 4)) {
            continue;
        }
        if (equip_type && (pWep->mAttr & 3) != equip_type) {
            continue;
        }
        if (!weapon_equip_check_by_parts(pWep)) {
            continue;
        }
        if (!DAT_00458fc0[search_opt & 0x3f](this, pWep, search_arg)) {
            continue;
        }
        flag = 0;
        if (type == -1) {
            if (DAT_00556a10.indicate_area_check(pWep->mPos, id)) {
                flag = 1;
            }
        } else {
            if (DAT_00556a10.indicate_area_check(pWep->mPos, id, type)) {
                flag = 1;
            }
        }
        if (!flag) {
            continue;
        }
        if (DAT_00556a10.m1c && DAT_00556a10.indicate_area_check(pWep->mPos, 3, 0)) {
            on_route_flag = 1;
        }
        if (search_opt & 0x80) {
            pLmap_info = DAT_00526f20.local_map_grid_calc(gpos, -1, pWep->mPos);
            if (pLmap_info) {
                wep_floor = DAT_00526f20.layer_no_get(pLmap_info, gpos[1], 0);
            }
        } else {
            wep_floor = my_floor;
        }
        if (!on_route_flag && DAT_00526f20.world_route_area_get(-1, pWep->mPos, 1) < 0) {
            continue;
        }
        dd = Vu0_distance(mPos, pWep->mPos);
        if (wep_floor == my_floor && dd < wep_dist) {
            pTg = pWep;
            wep_dist = dd;
        }
    }
    return pTg;
}

#endif
