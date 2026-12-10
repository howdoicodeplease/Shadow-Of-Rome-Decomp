// Recovered from emc_env_func.cpp: Emc_env_pos_get at 0x2936f0, 80 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_EMC_ENV_POS_GET_CPP
#define RECOVERED_EMC_ENV_POS_GET_CPP

#include "include/vu0.h"
class classEMNPC_EX { public: char pad[80]; sceVu0FVECTOR pos; };
class classEMNPC_UNIT { public: char pad[144]; sceVu0FVECTOR pos; };
class classEM_CONTROLLER { public: char pad[0x63c]; signed char target_type; char pad2[3]; void* pTarget; };
int Emc_env_pos_get(classEM_CONTROLLER* pCtrl, float* pos)
{
    switch (pCtrl->target_type) {
    case 0: {
        classEMNPC_EX* pEm = (classEMNPC_EX*)pCtrl->pTarget;
        sceVu0CopyVector(pos, pEm->pos);
        break;
    }
    case 1: {
        classEMNPC_UNIT* pUnit = (classEMNPC_UNIT*)pCtrl->pTarget;
        sceVu0CopyVector(pos, pUnit->pos);
        break;
    }
    }
    return 0;
}

#endif
