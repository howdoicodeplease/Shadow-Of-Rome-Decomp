// Recovered from em2b.cpp: em2b_emc_preset_func at 0x30cbf0, 212 bytes.
// jump table 0x4a0f40; cases 3,4 listed

// em2b_emc_preset_func at 0x30cbf0, 212 bytes.

#ifndef RECOVERED_EM2B_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM2B_EMC_PRESET_FUNC_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[4];
};

class classCHARACTER : public classOBJ_MODEL {
public:
    int aux_control_start(classOBJ_MODEL *pObj, void *func, unsigned int, unsigned int);
};

class classPLAYER : public classCHARACTER {
};

struct EM2B_FREE {
    unsigned char _pad_0[4];
    unsigned char m4;               // +0x4
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned char _pad_4[0x9a0 - 4];
    EM2B_FREE mFree;                // +0x9a0
};

class classEM_CTRLCODE {
public:
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x640];
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
};

extern classPLAYER *DAT_004e6e60;
extern unsigned int DAT_00552234;

void em2b_pl_ctrl(classPLAYER *pPl);

int em2b_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int, int, int, int)
{
    classEMNPC_CORE *pEm;
    EM2B_FREE *pFree;
    classPLAYER *pPl;

    pEm = ((classEM_CONTROLLER *)pEmc)->mpCtrl_env_class;
    pFree = &pEm->mFree;
    switch (id) {
    case 0:
        pPl = DAT_004e6e60;
        pFree->m4 = 0;
        if (pPl->aux_control_start(pEm, (void *)em2b_pl_ctrl, 0, 1) >= 0)
            return 1;
        break;
    case 1:
        pFree->m4 = 1;
        return 1;
    case 2:
        if (DAT_00552234 & 0x40)
            return 1;
        break;
    case 5:
        if (DAT_00552234 & 0x100)
            return 1;
        break;
    case 3:
    case 4:
        break;
    }
    return 0;
}

#endif
