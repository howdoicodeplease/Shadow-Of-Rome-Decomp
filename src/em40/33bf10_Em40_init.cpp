// Recovered from em40.cpp: Em40_init at 0x33bf10, 656 bytes.
// big10 clean C

#ifndef RECOVERED_EM40_INIT_CPP
#define RECOVERED_EM40_INIT_CPP

// Recovered from em40.cpp: Em40_init at 0x33bf10.
#ifndef RECOVERED_Em40_init_CPP
#define RECOVERED_Em40_init_CPP

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_MAN;
class classEM_CTRLCODE;
class classWORK_CORE;

struct EM40_ADJ_BOX {
    sceVu0FVECTOR mMin;             // +0x00
    sceVu0FVECTOR mMax;             // +0x10
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x664];
    short m664;                     // +0x664
    short m666;                     // +0x666
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x50 - 3];
    unsigned int mModel_flag;       // +0x50 (mModel)
    unsigned char _pad_54[0x90 - 0x54];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld_pos;         // +0xa0
    unsigned char _pad_b0[0x280 - 0xb0];
    unsigned char mAdj_obj[0x3b0 - 0x280]; // +0x280
    unsigned char mAdj_scr[0x69c - 0x3b0]; // +0x3b0
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[8];
    void *mpFall_func_adr;          // +0x6ac
    unsigned char _pad_6b0[0x6b8 - 0x6b0];
    void *mpAfter_prog_adr;         // +0x6b8
    unsigned char _pad_6bc[0x6c8 - 0x6bc];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[4];
    void *mpModel_ctrl_func_adr;    // +0x6d0
    unsigned char _pad_6d4[8];
    void *mpDead_reaction_set_func_adr; // +0x6dc
    unsigned char _pad_6e0[0x710 - 0x6e0];
    unsigned int mCtrl_attr;        // +0x710
    unsigned int mCtrl_attr2;       // +0x714
    unsigned char _pad_718[0xa00 - 0x718];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

extern unsigned short DAT_004be2e8;
extern EM40_ADJ_BOX DAT_00439b70[5];
extern EM40_ADJ_BOX DAT_00439ad0[5];
extern float DAT_00439c10[3];
extern int DAT_004c8a60;

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_motion_play_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_task_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_CORE *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_CORE *);
extern "C" void init(classADJ_OBJ *, classWORK_CORE *, int, unsigned int);
extern "C" void work_set(classADJ_OBJ *, float *, void *, float *);
extern "C" void adj_scr_init(classADJ_SCR_CYLINDER *, classADJ_SCR_MAN *, float *, float *, int, void *);
extern "C" void work_entry(classADJ_SCR_CYLINDER *, float, float, float, float, float, float, int);

extern "C" void em40_mot_set(void);
extern "C" void em40_play_mot(void);
extern "C" void Em40_task(void);
extern "C" void em40_move(void);
extern "C" void em40_action_ex_entrypoint(void);
extern "C" void em40_attack_entrypoint(void);
extern "C" void em40_emc_preset_func(void);
extern "C" void em40_damage(void);
extern "C" void em40_damage_set(void);
extern "C" void em40_die(void);
extern "C" void em40_dead_reaction_set(void);
extern "C" void em40_fall(void);
extern "C" void em40_model_ctrl(void);
extern "C" void em40_last_func(void);

void Em40_init(classEMNPC_CORE *pEm)
{
    int i;
    classEM_CONTROLLER *pCtrl;

    Human_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)em40_mot_set);
    Human_motion_play_func_entry(pEm, (void *)em40_play_mot);
    Human_task_func_entry(pEm, (void *)Em40_task);
    Human_each_move_func_entry(pEm, (void *)em40_move);
    Human_action_ex_func_entry(pEm, (void *)em40_action_ex_entrypoint);
    Human_attack_func_entry(pEm, (void *)em40_attack_entrypoint);
    preset_func_entry((classEM_CTRLCODE *)pEm->mpCtrl, (void *)em40_emc_preset_func);

    pEm->mpDamage_func_adr = (void *)em40_damage;
    pEm->mpDamage_set_func_adr = (void *)em40_damage_set;
    pEm->mpDie_func_adr = (void *)em40_die;
    pEm->mpDead_reaction_set_func_adr = (void *)em40_dead_reaction_set;
    pEm->mpFall_func_adr = (void *)em40_fall;
    pEm->mpModel_ctrl_func_adr = (void *)em40_model_ctrl;
    pEm->mpAfter_prog_adr = (void *)em40_last_func;

    init((classADJ_OBJ *)pEm->mAdj_obj, (classWORK_CORE *)pEm, 5, 1088);
    if (DAT_004be2e8 == 34) {
        for (i = 0; i < 5; i++) {
            work_set((classADJ_OBJ *)pEm->mAdj_obj, DAT_00439b70[i].mMin, 0, DAT_00439b70[i].mMax);
        }
    } else {
        for (i = 0; i < 5; i++) {
            work_set((classADJ_OBJ *)pEm->mAdj_obj, DAT_00439ad0[i].mMin, 0, DAT_00439ad0[i].mMax);
        }
    }
    adj_scr_init((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, (classADJ_SCR_MAN *)&DAT_004c8a60, pEm->mPos, pEm->mOld_pos, 5, pEm);
    for (i = 0; i < 5; i++) {
        work_entry((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, DAT_00439c10[0], DAT_00439c10[1], DAT_00439c10[2], 0.0f, 0.0f, 0.0f, 0);
    }
    pEm->mCtrl_attr |= 0x10000012;
    pEm->mCtrl_attr2 |= 0x18;
    pEm->mCtrl_attr &= ~0x80000;
    Human_init_last(pEm);
    if (pEm->mId == 75) {
        pCtrl = pEm->mpCtrl;
        if (pCtrl) {
            pCtrl->m666 *= 2;
            pCtrl->m664 *= 2;
        }
    }
    if (DAT_004be2e8 == 34) {
        pEm->mModel_flag |= 0x20000;
    }
}

#endif

#endif
