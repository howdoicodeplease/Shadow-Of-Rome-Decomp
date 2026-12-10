// Recovered from emf5.cpp: Emf5_init at 0x3a0070, 276 bytes.
// big10 clean C

#ifndef RECOVERED_EMF5_INIT_CPP
#define RECOVERED_EMF5_INIT_CPP

// Recovered from emf5.cpp: Emf5_init at 0x3a0070.
#ifndef RECOVERED_Emf5_init_CPP
#define RECOVERED_Emf5_init_CPP

class classEM_CTRLCODE;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x69c];
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[8];
    void *mpFall_func_adr;          // +0x6ac
    unsigned char _pad_6b0[0x6c8 - 0x6b0];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x6d8 - 0x6cc];
    void *mpPushed_check_func_adr;  // +0x6d8
    unsigned char _pad_6dc[0x710 - 0x6dc];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x75e - 0x714];
    signed char mChop_type_keep;    // +0x75e
    unsigned char _pad_75f[0xa00 - 0x75f];
    classEM_CTRLCODE *mpCtrl;       // +0xa00
    unsigned char _pad_a04[0x20];
    int mLadder_mot_id;             // +0xa24
};

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_CORE *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_CORE *);
extern "C" void weapon_equip(classEMNPC_CORE *, int, int, int, int, float *, int);
extern "C" void Hp_bar_init(unsigned char);

extern "C" void emf5_mot_set(void);
extern "C" void emf5_move(void);
extern "C" void emf5_action_ex_entrypoint(void);
extern "C" void emf5_attack_entrypoint(void);
extern "C" void emf5_emc_preset_func(void);
extern "C" void emf5_damage(void);
extern "C" void emf5_damage_set(void);
extern "C" void emf5_die(void);
extern "C" void emf5_fall(void);
extern "C" void Em04_pushed_check(void);

void Emf5_init(classEMNPC_CORE *pEm)
{
    Human_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)emf5_mot_set);
    Human_each_move_func_entry(pEm, (void *)emf5_move);
    Human_action_ex_func_entry(pEm, (void *)emf5_action_ex_entrypoint);
    Human_attack_func_entry(pEm, (void *)emf5_attack_entrypoint);
    preset_func_entry(pEm->mpCtrl, (void *)emf5_emc_preset_func);

    pEm->mpDamage_func_adr = (void *)emf5_damage;
    pEm->mpDamage_set_func_adr = (void *)emf5_damage_set;
    pEm->mpDie_func_adr = (void *)emf5_die;
    pEm->mpFall_func_adr = (void *)emf5_fall;
    pEm->mpPushed_check_func_adr = (void *)Em04_pushed_check;
    pEm->mLadder_mot_id = 249;

    pEm->mCtrl_attr |= 0x10000;
    pEm->mCtrl_attr &= ~0x80000;

    Human_init_last(pEm);
    weapon_equip(pEm, 193, 0, 0, 12, 0, -1);
    pEm->mChop_type_keep = -1;
    Hp_bar_init(1);
}

#endif

#endif
