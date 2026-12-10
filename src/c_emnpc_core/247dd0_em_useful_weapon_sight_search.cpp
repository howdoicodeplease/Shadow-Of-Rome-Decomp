// Recovered from c_emnpc_core.cpp: em_useful_weapon_sight_search at 0x247dd0, 1016 bytes.
// weapon sight search; byte casts off this give the hoisted &m8/&m9 stack slots

// classEMNPC_CORE::em_useful_weapon_sight_search at 0x247dd0, 1016 bytes.

#ifndef RECOVERED_EM_USEFUL_WEAPON_SIGHT_SEARCH_CPP
#define RECOVERED_EM_USEFUL_WEAPON_SIGHT_SEARCH_CPP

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

class classWORLD_MAP {
public:
    int route_area_num_get(int);
    int world_route_area_get(int, float *, int);
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *, int, float *);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *, int, int);
};

struct EMPLOT_INDICATE_AREA_WORK;

class classENEMY_PLOT {
public:
    EMPLOT_INDICATE_AREA_WORK *indicate_area_check(float *, int, int);
};

struct PARTS_INFO {
    unsigned char _pad_0[14];
    unsigned char mJoint;               // +0xe
};

struct JOINT_WORK {
    sceVu0FMATRIX mMtx;
};

class classWORK_CORE;
class classEMNPC_CORE;
typedef int (*WEP_SEARCH_FUNC)(classEMNPC_CORE *, classWEAPON *, unsigned long);

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mKind;                // +0x08
    unsigned char mType;                // +0x09
    unsigned char _pad_a[0x90 - 0xa];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    JOINT_WORK *mpJoint;                // +0xe0
    int weapon_equip_check_by_parts(classWEAPON *pWep);
    classWEAPON * em_useful_weapon_sight_search(float sight_rad, short sight_ang, short sight_ang_x, unsigned long equip_type, int search_opt, unsigned long search_arg, int sight_dir, int oc_flag);
};

extern classWORLD_MAP DAT_00526f20;
extern WORK_MAN_LIST *DAT_004e69f0;
extern WEP_SEARCH_FUNC DAT_00458fc0[];
extern classENEMY_PLOT DAT_00556a10;
extern int DAT_00556a2c;
extern PARTS_INFO **DAT_00432c40[];

float Vu0_distance(float *, float *);
int Dir_get_xy(float *, float *, short *, short *);
short Dir_ck(short, short, short);
int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);

classWEAPON * classEMNPC_CORE::em_useful_weapon_sight_search(float sight_rad, short sight_ang, short sight_ang_x, unsigned long equip_type, int search_opt, unsigned long search_arg, int sight_dir, int oc_flag)
{
    WORK_MAN_LIST * pList;
    classWEAPON * pWep;
    classWEAPON * pTg;
    float wep_dist;
    float dd;
    unsigned long equip_ok;
    short dir;
    short dir2;
    short ck_ang;
    short ck_ang2;
    int neck_dir;
    int on_route_flag;
    int my_floor;
    int wep_floor;
    WMAP_LOCAL_MAP_INFO * pLmap_info;
    sceVu0IVECTOR gpos;

    on_route_flag = 0;
    pTg = 0;
    wep_dist = 3.4028235e+38f;
    my_floor = -1;
    wep_floor = -1;
    if (sight_dir == -1)
        neck_dir = mDir_y;
    else
        neck_dir = sight_dir;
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
        equip_ok = 0;
        if (equip_type & 3) {
            if ((pWep->mAttr & 3) == equip_type) {
                equip_ok = 1;
            }
        } else if (equip_type & 0x40) {
            if ((pWep->mAttr & 0x40) == equip_type) {
                equip_ok = 1;
            }
        }
        if (equip_type && !equip_ok) {
            continue;
        }
        if (!weapon_equip_check_by_parts(pWep)) {
            continue;
        }
        if (!DAT_00458fc0[search_opt & 0x3f](this, pWep, search_arg)) {
            continue;
        }
        dd = Vu0_distance(mPos, pWep->mPos);
        if (!(dd < sight_rad)) {
            continue;
        }
        Dir_get_xy(mPos, pWep->mPos, &dir2, &dir);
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
        if (DAT_00556a2c && DAT_00556a10.indicate_area_check(pWep->mPos, 3, 0)) {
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
        if (!on_route_flag && DAT_00526f20.world_route_area_get(-1, pWep->mPos, 0) < 0) {
            continue;
        }
        if (oc_flag && Obstruct_check((classWORK_CORE *)this, pWep->mPos, mpJoint[DAT_00432c40[*(unsigned char *)((char *)this + 8)][*(unsigned char *)((char *)this + 9)]->mJoint].mMtx[3], 261)) {
            continue;
        }
        if (my_floor == wep_floor && dd < wep_dist) {
            pTg = pWep;
            wep_dist = dd;
        }
    }
    return pTg;
}

#endif
