// Recovered from emc_env_func.cpp: Emc_env_setpos_dist_calc at 0x28dde0, 180 bytes.

// Recovered from emc_env_func.cpp: Emc_env_setpos_dist_calc at 0x28dde0, 180 bytes.
// Distance between the controller's two set positions: world-map local
// positions for an environment object (type 0), or the unit's two stored
// vectors for an NPC unit (type 1).

#ifndef RECOVERED_EMC_ENV_SETPOS_DIST_CALC_CPP
#define RECOVERED_EMC_ENV_SETPOS_DIST_CALC_CPP

#include "include/vu0.h"

class classWORLD_MAP;
class WMAP_LOCAL_MAP_INFO;

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int m44;                    // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR m50;          // +0x50
    unsigned char _pad_60[0x10];
    sceVu0FVECTOR m70;          // +0x70
    unsigned char _pad_80[2];
    short m82;                  // +0x82
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR m90;          // +0x90
    unsigned char _pad_a0[0x2f0];
    sceVu0FVECTOR m390;         // +0x390
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1596];
    signed char mCtrl_env_type; // +0x63c
    unsigned char _pad_63d[3];
    void *mpCtrl_env_class;     // +0x640
};

extern classWORLD_MAP World_map;

WMAP_LOCAL_MAP_INFO *local_map_pos_calc(classWORLD_MAP *, float *, int, float *);
float Vu0_distance(float *, float *);

float Emc_env_setpos_dist_calc(classEM_CONTROLLER *pCtrl)
{
    sceVu0FVECTOR wpos0;
    sceVu0FVECTOR wpos1;
    classEMNPC_UNIT *pUnit;
    classEMNPC_CORE *pEm;

    switch (pCtrl->mCtrl_env_type) {
    case 0:
        pUnit = (classEMNPC_UNIT *)pCtrl->mpCtrl_env_class;
        local_map_pos_calc(&World_map, wpos0, pUnit->m44, pUnit->m50);
        local_map_pos_calc(&World_map, wpos1, pUnit->m82, pUnit->m70);
        break;
    case 1:
        pEm = (classEMNPC_CORE *)pCtrl->mpCtrl_env_class;
        sceVu0CopyVector(wpos0, pEm->m90);
        sceVu0CopyVector(wpos1, pEm->m390);
        break;
    }
    return Vu0_distance(wpos0, wpos1);
}

#endif
