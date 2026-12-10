// Recovered from npc01.cpp: Npc01_init at 0x279f20, 392 bytes.
// big10 clean C

#ifndef RECOVERED_NPC01_INIT_CPP
#define RECOVERED_NPC01_INIT_CPP

// Recovered from npc01.cpp: Npc01_init at 0x279f20.
#ifndef RECOVERED_Npc01_init_CPP
#define RECOVERED_Npc01_init_CPP

class classEM_CTRLCODE;
class classWEAPON;

struct HIT_WORK {
    unsigned char _pad_0[0x30];
    float m30;                      // +0x30
};

class classLOCKON {
public:
    unsigned char _pad_0[12];
};

class classMODEL {
public:
    unsigned char _pad_0[448];
};

struct NPC01_FREE {
    unsigned char _pad_0[5];
    signed char m5;                 // +0x05
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x12];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;              // +0x50
    unsigned char _pad_210[0x3a6 - 0x210];
    short mSecall_check;            // +0x3a6
    unsigned char _pad_3a8[0x43c - 0x3a8];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_448[0x4d2 - 0x448];
    signed char mCloth_se_flag;     // +0x4d2
    unsigned char _pad_4d3[0x51c - 0x4d3];
    classWEAPON *mpWeapon[13];      // +0x51c
    unsigned char _pad_550[0x69c - 0x550];
    void *mpDamage_func_adr;        // +0x69c
    unsigned char _pad_6a0[8];
    void *mpTalk_func_adr;          // +0x6a8
    void *mpFall_func_adr;          // +0x6ac
    unsigned char _pad_6b0[0x6c8 - 0x6b0];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[4];
    void *mpModel_ctrl_func_adr;    // +0x6d0
    void *mpCloth_chg_func_adr;     // +0x6d4
    unsigned char _pad_6d8[0x710 - 0x6d8];
    unsigned int mCtrl_attr;        // +0x710
    unsigned int mCtrl_attr2;       // +0x714
    unsigned char _pad_718[0x7dc - 0x718];
    float mDown_adj_obj_size_y;     // +0x7dc
    unsigned char _pad_7e0[0x9a0 - 0x7e0];
    NPC01_FREE mFree;               // +0x9a0
    unsigned char _pad_9a6[0xa00 - 0x9a6];
    classEM_CTRLCODE *mpCtrl;       // +0xa00
};

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_CORE *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void Hp_bar_init(unsigned char);
extern "C" HIT_WORK *get_hit_work_adr(classLOCKON *, int);

extern "C" void npc01_mot_set(void);
extern "C" void npc01_move(void);
extern "C" void npc01_action_entrypoint(void);
extern "C" void func_278110(void);
extern "C" void npc01_emc_preset_func(void);
extern "C" void func_2774e0(void);
extern "C" void npc01_fall(void);
extern "C" void npc01_cloth_change(void);
extern "C" void npc01_damage(void);
extern "C" void npc01_damage_set(void);
extern "C" void npc01_model_ctrl(void);

void Npc01_init(classEMNPC_CORE *pEm)
{
    NPC01_FREE *pFree;
    HIT_WORK *pHit;
    int flag;

    Human_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)npc01_mot_set);
    Human_each_move_func_entry(pEm, (void *)npc01_move);
    Human_action_ex_func_entry(pEm, (void *)npc01_action_entrypoint);
    Human_attack_func_entry(pEm, (void *)func_278110);
    preset_func_entry(pEm->mpCtrl, (void *)npc01_emc_preset_func);

    pEm->mpTalk_func_adr = (void *)func_2774e0;
    pEm->mpFall_func_adr = (void *)npc01_fall;
    pEm->mpCloth_chg_func_adr = (void *)npc01_cloth_change;
    pEm->mpDamage_func_adr = (void *)npc01_damage;
    pEm->mpDamage_set_func_adr = (void *)npc01_damage_set;
    pFree = &pEm->mFree;
    flag = 0;
    pEm->mpModel_ctrl_func_adr = (void *)npc01_model_ctrl;

    pEm->mCtrl_attr |= 0x2000080;
    pEm->mCtrl_attr &= ~0x80000;
    pFree->m5 = -1;
    if (pEm->mpWeapon[11] == 0) {
        flag = 1;
    }
    parts_disp_change(&pEm->mModel, flag, 8);
    pFree->m5 = flag;
    pEm->mCloth_se_flag = flag ^ 1;
    pEm->mRno1 = 1;
    pEm->mRno2 = 0;
    pEm->mRno3 = 0;
    pEm->mSecall_check = 0;
    if (pEm->mId < 17) {
        pHit = get_hit_work_adr(&pEm->mLockon, 0);
        if (pHit) {
            pHit->m30 = 300.0f;
        }
        Hp_bar_init(1);
        pEm->mCtrl_attr2 |= 0x80;
    }
    pEm->mDown_adj_obj_size_y = 0.5f;
}

#endif

#endif
