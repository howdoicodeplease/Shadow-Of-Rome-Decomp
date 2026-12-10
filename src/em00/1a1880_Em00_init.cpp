// Recovered from em00.cpp: Em00_init at 0x1a1880, 504 bytes.
// big10 clean C

#ifndef RECOVERED_EM00_INIT_CPP
#define RECOVERED_EM00_INIT_CPP

// Recovered from em00.cpp: Em00_init at 0x1a1880.
#ifndef RECOVERED_Em00_init_CPP
#define RECOVERED_Em00_init_CPP

class classEM_CTRLCODE;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x664];
    short m664;                     // +0x664
    short m666;                     // +0x666
    unsigned char _pad_668[0xba6 - 0x668];
    short mba6;                     // +0xba6
};

struct EM00_FREE {
    unsigned char _pad_0[0x30];
    unsigned char m30;              // +0x30
    unsigned char _pad_31[3];
    short m34;                      // +0x34
    short m36;                      // +0x36
    short m38;                      // +0x38
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0xd];
    unsigned char mCtrl_type;       // +0x10
    unsigned char _pad_11[0x453 - 0x11];
    unsigned char mWep_guard_enable_flag; // +0x453
    unsigned char _pad_454[0x69c - 0x454];
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[8];
    void *mpFall_func_adr;          // +0x6ac
    void *mpDemo_func_adr;          // +0x6b0
    unsigned char _pad_6b4[0x6c8 - 0x6b4];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x6d8 - 0x6cc];
    void *mpPushed_check_func_adr;  // +0x6d8
    void *mpDead_reaction_set_func_adr; // +0x6dc
    unsigned char _pad_6e0[0x710 - 0x6e0];
    unsigned int mCtrl_attr;        // +0x710
    unsigned int mCtrl_attr2;       // +0x714
    unsigned char _pad_718[0x72d - 0x718];
    signed char mCounter_guard_trg_count; // +0x72d
    unsigned char _pad_72e[0x768 - 0x72e];
    signed char mFracture_chain_id[8]; // +0x768
    unsigned char _pad_770[0x784 - 0x770];
    short mStun_point_max_tbl[3];   // +0x784
    unsigned char _pad_78a[0x9a0 - 0x78a];
    EM00_FREE mFree;                // +0x9a0
    unsigned char _pad_9da[0xa00 - 0x9da];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    unsigned char _pad_a04[0x20];
    int mLadder_mot_id;             // +0xa24
};

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_motion_play_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_CORE *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_CORE *);

extern "C" void em00_mot_set(void);
extern "C" void em00_play_mot(void);
extern "C" void em00_move(void);
extern "C" void em00_action_ex_entrypoint(void);
extern "C" void em00_attack_entrypoint(void);
extern "C" void em00_emc_preset_func(void);
extern "C" void em00_damage(void);
extern "C" void em00_damage_set(void);
extern "C" void Em00_die(void);
extern "C" void em00_fall(void);
extern "C" void em00_demo(void);
extern "C" void Em01_pushed_check(void);
extern "C" void em00_dead_reaction_set(void);

void Em00_init(classEMNPC_CORE *pEm)
{
    EM00_FREE *pFree;
    classEM_CONTROLLER *pCtrl;

    pFree = &pEm->mFree;
    pEm->mFracture_chain_id[0] = 0;
    pEm->mFracture_chain_id[1] = 1;
    pEm->mFracture_chain_id[4] = 2;

    Human_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)em00_mot_set);
    Human_motion_play_func_entry(pEm, (void *)em00_play_mot);
    Human_each_move_func_entry(pEm, (void *)em00_move);
    Human_action_ex_func_entry(pEm, (void *)em00_action_ex_entrypoint);
    Human_attack_func_entry(pEm, (void *)em00_attack_entrypoint);
    preset_func_entry((classEM_CTRLCODE *)pEm->mpCtrl, (void *)em00_emc_preset_func);

    pEm->mpDamage_func_adr = (void *)em00_damage;
    pEm->mpDamage_set_func_adr = (void *)em00_damage_set;
    pEm->mpFall_func_adr = (void *)em00_fall;
    pEm->mpPushed_check_func_adr = (void *)Em01_pushed_check;
    pEm->mpDemo_func_adr = (void *)em00_demo;
    pEm->mLadder_mot_id = 20;
    pEm->mWep_guard_enable_flag = 1;
    pEm->mpDie_func_adr = (void *)Em00_die;

    pEm->mCtrl_attr |= 0x1010010;
    pEm->mCtrl_attr2 |= 2;

    Human_init_last(pEm);
    pEm->mCounter_guard_trg_count = 3;
    if (pEm->mId != 0 || pEm->mCtrl_type != 32) {
        pEm->mCtrl_attr |= 0x100000;
    } else {
        pEm->mStun_point_max_tbl[0] *= 10;
        pEm->mStun_point_max_tbl[1] *= 10;
        pEm->mStun_point_max_tbl[2] *= 10;
        pEm->mCounter_guard_trg_count = 2;
        pFree->m30 = 1;
    }
    pCtrl = pEm->mpCtrl;
    if (pCtrl != 0) {
        pCtrl->m666 = pCtrl->m664 * 2;
    }
    pCtrl->m666 = 80;
    pEm->mpDead_reaction_set_func_adr = (void *)em00_dead_reaction_set;
    pFree->m34 = pCtrl->m664;
    pFree->m36 = pCtrl->m666;
    pFree->m38 = pCtrl->mba6;
}

#endif

#endif
