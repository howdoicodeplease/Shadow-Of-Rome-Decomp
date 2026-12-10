// Recovered from npc01.cpp: npc01_emc_preset_func at 0x277cb0, 348 bytes.
// npc01_emc_preset_func

#ifndef RECOVERED_NPC01_EMC_PRESET_FUNC_CPP
#define RECOVERED_NPC01_EMC_PRESET_FUNC_CPP

// npc01_emc_preset_func  0x277cb0  (348 bytes)
// NPC01 controller preset callback: 0 hands the player's control to the
// NPC01 player-control routine, 1 sets the follow flag, 2 counts frames
// with the player's sight blocked and writes the result to register 39.

struct RES_PARTS {
    unsigned char _pad_0[0xa];
    unsigned char mJnt;             // +0xa
};

struct JOINT_MTX {
    float m[3][4];
    float mPos[4];                  // +0x30
};

extern RES_PARTS **DAT_00432c40[];

class classOBJ_MODEL {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0xe0 - 0xa];
    JOINT_MTX *mpBase;              // +0xe0
};

class classCHARACTER : public classOBJ_MODEL {
public:
    int aux_control_start(classOBJ_MODEL *pObj, void *func, unsigned int, unsigned int);
};

class classPLAYER : public classCHARACTER {
};

struct NPC01_FREE {
    unsigned char _pad_0[6];
    unsigned char mFollow;          // +0x6
    unsigned char _pad_7[0x19 - 7];
    signed char mBlock_cnt;         // +0x19
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned char _pad_e4[0x9a0 - 0xe4];
    NPC01_FREE mFree;               // +0x9a0
};

struct SIGHT_INFO {
    unsigned char _pad_0[0x71];
    signed char mParts_id;          // +0x71
};

class classEM_CTRLCODE {
public:
    void write_reg(int no, float val, int reg);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x640];
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[4];
    SIGHT_INFO *m648;               // +0x648
};

class classLOCKON_MAN {
public:
    int sight_obstruct_check(classOBJ_MODEL *, float *, classOBJ_MODEL *, int);
};

extern classLOCKON_MAN DAT_004e7080;
extern classPLAYER *DAT_004e6e60;

void npc01_pl_ctrl(classPLAYER *pPl);

int npc01_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int, int, int, int)
{
    classEM_CONTROLLER *pCtrl;
    classEMNPC_CORE *pNpc;
    NPC01_FREE *pFree;
    classPLAYER *pPl;
    int parts_id;

    pCtrl = (classEM_CONTROLLER *)pEmc;
    pNpc = pCtrl->mpCtrl_env_class;
    pFree = &pNpc->mFree;
    pPl = DAT_004e6e60;
    switch (id) {
    case 0:
        pFree->mFollow = 0;
        if (pPl->aux_control_start(pNpc, (void *)npc01_pl_ctrl, 0, 1) >= 0)
            return 1;
        break;
    case 1:
        pFree->mFollow = 1;
        return 1;
    case 2:
        parts_id = 0;
        if (pCtrl->m648)
            parts_id = pCtrl->m648->mParts_id;
        if (DAT_004e7080.sight_obstruct_check(pPl,
                pPl->mpBase[DAT_00432c40[pPl->mRes_group][pPl->mRes_id]->mJnt].mPos, pNpc, parts_id)) {
            pFree->mBlock_cnt++;
            if (pFree->mBlock_cnt >= 5) {
                pFree->mBlock_cnt = 5;
                pEmc->write_reg(0, 0.0f, 39);
                break;
            }
        } else {
            pFree->mBlock_cnt = 0;
        }
        pEmc->write_reg(1, 1.0f, 39);
        break;
    }
    return 0;
}

#endif
