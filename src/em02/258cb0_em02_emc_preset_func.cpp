// Recovered from em02.cpp: em02_emc_preset_func at 0x258cb0, 136 bytes.
// the id test is a one-case switch

#ifndef RECOVERED_EM02_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM02_EMC_PRESET_FUNC_CPP

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
    int around_wall_check_main(float* pos, int mode, float dist, int flag);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x5d4];
    int m5d4;
    unsigned char _pad_5d8[0x640 - 0x5d8];
    classEMNPC_CORE* pEm;
};

class classEM_CTRLCODE;

int em02_emc_preset_func(classEM_CTRLCODE* pEmc, int id, int, int, int, int)
{
    classEM_CONTROLLER* pCtrl = (classEM_CONTROLLER*)pEmc;
    classEMNPC_CORE* pEm = pCtrl->pEm;
    sceVu0FVECTOR vec;
    int rep;
    switch (id) {
    case 0:
        sceVu0CopyVector(vec, pEm->pos);
        vec[1] += 180.0f;
        rep = pEm->around_wall_check_main(vec, 0, 200.0f, 0x80000055);
        pCtrl->m5d4 = rep;
        if (rep) {
            return 1;
        }
        break;
    }
    return 0;
}

#endif
