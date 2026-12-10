// Recovered from em00.cpp: em00_emc_preset_func at 0x19bdd0, 480 bytes.
// small clean C

#ifndef RECOVERED_EM00_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM00_EMC_PRESET_FUNC_CPP

class classOM {
public:
    unsigned char mAttr;            // +0x0
    unsigned char _pad_1;
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;           // +0x0
    classOM *pWork;                 // +0x4
};

struct EM00_FREE {
    unsigned char _pad_0[0x31];
    signed char m31;                // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x9a0 - 0xa0];
    EM00_FREE mFree;                // +0x9a0
};

class classEM_CTRLCODE {
public:
    void write_reg(int ival, float fval, int reg);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x640];
    classEMNPC_EX *mpEm;            // +0x640
    unsigned char _pad_644[0x6e4 - 0x644];
    classOM *mpTarget_om;           // +0x6e4
};

extern classPLAYER *DAT_004e6e60;
extern WORK_MAN_LIST *DAT_004e6a00;

extern short Dir_get(float, float, float, float);
extern float Vu0_distance(float *, float *);
extern short Dir_ck(short, short, short);

int em00_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int, int, int, int)
{
    classEM_CONTROLLER *pCtrl;
    classEMNPC_EX *pEm;
    int result;
    EM00_FREE *pFree;
    short pl_dir;
    short om_dir;
    classPLAYER *pPl;
    classOM *pTg_1st;
    classOM *pTg_2nd;
    WORK_MAN_LIST *pList;
    classOM *pOm;
    float dis;
    float dis_near_1st;
    float dis_near_2nd;

    pCtrl = (classEM_CONTROLLER *)pEmc;
    pEm = pCtrl->mpEm;
    pFree = &pEm->mFree;
    switch (id) {
    case 0:
        pPl = DAT_004e6e60;
        pTg_1st = 0;
        pTg_2nd = 0;
        pl_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pPl->mPos[0], pPl->mPos[2]);
        dis_near_1st = dis_near_2nd = 3.4028235e38f;
        for (pList = DAT_004e6a00; pList; pList = pList->pNext) {
            pOm = pList->pWork;
            if (pOm->mAttr & 8) {
                continue;
            }
            if (pOm->mLife < 0) {
                continue;
            }
            if (pOm->mType != 48) {
                continue;
            }
            dis = Vu0_distance(pEm->mPos, pOm->mPos);
            om_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pOm->mPos[0], pOm->mPos[2]);
            if (Dir_ck(pl_dir, om_dir, 1024)) {
                if (dis < dis_near_1st) {
                    pTg_1st = pOm;
                    dis_near_1st = dis;
                }
            }
            if (dis < dis_near_2nd) {
                pTg_2nd = pOm;
                dis_near_2nd = dis;
            }
        }
        result = 0;
        if (pTg_1st) {
            pCtrl->mpTarget_om = pTg_1st;
            result = 1;
        } else if (pTg_2nd) {
            pCtrl->mpTarget_om = pTg_2nd;
            result = 1;
        }
        pEmc->write_reg(result, result, 39);
        break;
    case 1:
        pEmc->write_reg(pFree->m31, pFree->m31, 32);
        break;
    }
    return 0;
}

#endif
