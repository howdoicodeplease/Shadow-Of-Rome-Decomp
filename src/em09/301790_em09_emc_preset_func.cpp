// Recovered from em09.cpp: em09_emc_preset_func at 0x301790, 244 bytes.
// Fable clean C

#ifndef RECOVERED_EM09_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM09_EMC_PRESET_FUNC_CPP

class classCHARACTER;
class classOBJ_MODEL;
class classPLAYER;
class classEM_CONTROLLER;

struct EM09_FREE {
    signed char mFlag;             // +0x0
    unsigned char m1;
    unsigned char m2;
    unsigned char mCtrl;           // +0x3
};

class classEMNPC_CORE {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x30 - 3];
    unsigned long mCondition;      // +0x30
    unsigned char _pad_38[0x48c - 0x38];
    signed char m48c;              // +0x48c
    unsigned char _pad_48d[0x9a0 - 0x48d];
    EM09_FREE mFree;               // +0x9a0
};

class classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x640];
    classEMNPC_CORE *pEm;          // +0x640
    unsigned char _pad_644[0x69c - 0x644];
    classEMNPC_CORE *pEm2;         // +0x69c
};

extern classPLAYER *DAT_004e6e60;
extern "C" void em09_pl_ctrl(classPLAYER *);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_CORE *, void (*)(classPLAYER *), int, int);

int em09_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int p2, int p3, int p4, int p5)
{
    classEM_CONTROLLER *pCtrl;
    classEMNPC_CORE *pEm;
    classEMNPC_CORE *pEm2;
    EM09_FREE *pFree;
    EM09_FREE *pFree2;
    classPLAYER *pPl;

    pEm = pEmc->pEm;
    pFree = &pEm->mFree;
    switch (id) {
    case 0:
        pPl = DAT_004e6e60;
        pFree->mCtrl = 0;
        if (aux_control_start(pPl, pEm, em09_pl_ctrl, 0, 0) < 0)
            break;
        return 1;
    case 1:
        pFree->mCtrl = 1;
        return 1;
    case 2:
        pEm2 = pEmc->pEm2;
        pFree2 = &pEm2->mFree;
        if (pEm2) {
            if (pEm2->mGroup == 2 && (pEm2->mId == 9 || pEm2->mId == 12)) {
                if ((pEm2->mCondition & 0x100000000) && !pEm2->m48c && !pFree2->mFlag) {
                    pFree2->mFlag = 1;
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

#endif
