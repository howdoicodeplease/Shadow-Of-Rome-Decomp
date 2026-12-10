// Recovered from emc_env_func.cpp: Emc_env_target_dist_calc at 0x28dff0, 504 bytes.

#ifndef RECOVERED_EMC_ENV_TARGET_DIST_CALC_CPP
#define RECOVERED_EMC_ENV_TARGET_DIST_CALC_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_dist_calc at 0x28dff0, 504 bytes.
// Distance on the XZ plane between the controller's environment (a unit's
// world position, or a character's position) and a target. Without a target
// it returns FLT_MAX. Unless no_floor is set, targets on another floor layer
// whose route area differs are pushed out to 999999.

#include "include/vu0.h"

class classWORLD_MAP;
struct WMAP_LOCAL_MAP_INFO;

class classWORK_CORE {
public:
    unsigned char mBe_flag;             // +0x0
    unsigned char mGroup;               // +0x1
    unsigned char _pad_2[0x8e];
    sceVu0FVECTOR mPos;                 // +0x90
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int mArea_no;                       // +0x44
    unsigned char _pad_48[0x8];
    sceVu0FVECTOR mPos;                 // +0x50
};

class classEMNPC_CORE : public classWORK_CORE {
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mCtrl_env_type;         // +0x63c
    unsigned char _pad_63d[3];
    void *mpCtrl_env_class;             // +0x640
};

extern unsigned char DAT_00526f20[];
extern "C" float sqrtf(float);
extern "C" WMAP_LOCAL_MAP_INFO * world_pos_calc(void *, float *, int, float *);
extern "C" WMAP_LOCAL_MAP_INFO * local_map_grid_calc(void *, int *, int, float *);
extern "C" int layer_no_get(void *, WMAP_LOCAL_MAP_INFO *, int, int);
extern "C" int local_route_area_get(void *, int, float *);

float Emc_env_target_dist_calc(classEM_CONTROLLER * pCtrl, classWORK_CORE * pTarget, int no_floor)
{
    classWORK_CORE * pObj;
    sceVu0FVECTOR wpos0;
    sceVu0FVECTOR wpos1;
    WMAP_LOCAL_MAP_INFO * pLmap_info;
    sceVu0IVECTOR gpos;
    int my_floor;
    int tg_floor;
    float dist;
    classEMNPC_UNIT * pUnit;
    classEMNPC_CORE * pEm;

    pObj = pTarget;
    switch (pCtrl->mCtrl_env_type) {
    case 0:
        pUnit = (classEMNPC_UNIT *)pCtrl->mpCtrl_env_class;
        world_pos_calc(DAT_00526f20, wpos0, pUnit->mArea_no, pUnit->mPos);
        if (pObj == 0)
            return 3.4028235e38f;
        switch (pObj->mGroup) {
        case 0:
            world_pos_calc(DAT_00526f20, wpos1, -1, pObj->mPos);
            break;
        }
        break;
    case 1:
        pEm = (classEMNPC_CORE *)pCtrl->mpCtrl_env_class;
        sceVu0CopyVector(wpos0, pEm->mPos);
        if (pObj != 0)
            sceVu0CopyVector(wpos1, pObj->mPos);
        break;
    }
    if (pObj != 0) {
        dist = sqrtf((wpos1[0] - wpos0[0]) * (wpos1[0] - wpos0[0]) +
                     (wpos1[2] - wpos0[2]) * (wpos1[2] - wpos0[2]));
        if (!no_floor) {
            if ((pLmap_info = local_map_grid_calc(DAT_00526f20, gpos, -1, wpos0)) != 0) {
                my_floor = layer_no_get(DAT_00526f20, pLmap_info, gpos[1], 0);
                if ((pLmap_info = local_map_grid_calc(DAT_00526f20, gpos, -1, wpos1)) != 0) {
                    tg_floor = layer_no_get(DAT_00526f20, pLmap_info, gpos[1], 0);
                    if (my_floor != tg_floor) {
                        if (local_route_area_get(DAT_00526f20, -1, wpos0) !=
                            local_route_area_get(DAT_00526f20, -1, wpos1))
                            dist = 999999.0f;
                    }
                }
            }
        }
        return dist;
    }
    return 3.4028235e38f;
}

#endif
