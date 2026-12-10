// Recovered from c_em_controller.cpp: coded_func13 at 0x231ad0, 312 bytes.

// Recovered from c_em_controller.cpp: coded_func13 at 0x231ad0, 312 bytes.
// Team battle: sends the controlled character toward the indicate area
// nearest its team's last stone. Claims a free area near the stone (and,
// outside map 276, its area model), records the character as the area's
// leader and sets the destination with a 150 unit radius. Returns 1 when a
// destination was set.

#ifndef RECOVERED_CODED_FUNC13_CPP
#define RECOVERED_CODED_FUNC13_CPP

#include "include/vu0.h"

class classWORK_CORE;
class classCHARACTER;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;         // +0x90
};

struct EMPLOT_INDICATE_AREA_WORK {
    unsigned char _pad_0[0xc];
    classCHARACTER *mpReader;   // +0xc
};

class classCOLOSSEUM {
public:
    classOBJ_MODEL *team_battle_last_stone_area_get(int team);
};

class classENEMY_PLOT {
public:
    EMPLOT_INDICATE_AREA_WORK *free_indicate_area_get_near(float *pos, int id, int type);
    classOBJ_MODEL *indicate_area_model_get(EMPLOT_INDICATE_AREA_WORK *pWork, int group, int id);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    classWORK_CORE *mpCtrl_env_class;   // +0x640
    unsigned char _pad_644[0x6f0 - 0x644];
    sceVu0FVECTOR mDst_pos;             // +0x6f0
    float mDst_r;                       // +0x700
};

extern classCOLOSSEUM DAT_0055f830;
extern classENEMY_PLOT DAT_00556a10;
extern unsigned short DAT_004be2e8;

unsigned int Emc_env_char_group_get(classWORK_CORE *pTarget);

int coded_func13(classEM_CONTROLLER *pCtrl)
{
    EMPLOT_INDICATE_AREA_WORK *pWork;
    classOBJ_MODEL *pObj = 0;
    classCHARACTER *pReader;
    int team;

    switch (Emc_env_char_group_get(pCtrl->mpCtrl_env_class)) {
    case 1:
        pObj = DAT_0055f830.team_battle_last_stone_area_get(0);
        team = 1;
        break;
    case 2:
        pObj = DAT_0055f830.team_battle_last_stone_area_get(1);
        team = 0;
        break;
    }
    if (pObj == 0) {
        return 0;
    }
    pWork = DAT_00556a10.free_indicate_area_get_near(pObj->mPos, 4, team);
    if (pWork == 0) {
        return 0;
    }
    if (DAT_004be2e8 != 276) {
        pObj = DAT_00556a10.indicate_area_model_get(pWork, 8, 82);
        if (pObj == 0) {
            return 0;
        }
    }
    pWork->mpReader = (classCHARACTER *)pCtrl->mpCtrl_env_class;
    sceVu0CopyVector(pCtrl->mDst_pos, pObj->mPos);
    pCtrl->mDst_r = 150.0f;
    return 1;
}

#endif
