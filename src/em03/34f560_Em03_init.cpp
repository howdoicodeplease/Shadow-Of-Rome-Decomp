// Recovered from em03.cpp: Em03_init at 0x34f560, 272 bytes.
// written from Em01_init's shape

// Recovered from em03.cpp: Em03_init at 0x34f560, 276 bytes.
// Base human init for em03: registers the motion/action/attack entries and
// installs the em03 per-state function pointers (Em01_init's sibling).

#ifndef RECOVERED_EM03_INIT_CPP
#define RECOVERED_EM03_INIT_CPP

class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x15];
    unsigned char m15;              // +0x15
    unsigned char m16;              // +0x16
    unsigned char m17;              // +0x17
    unsigned char _pad_18[0x69c - 0x18];
    void *m69c;                     // +0x69c
    void *m6a0;                     // +0x6a0
    unsigned char _pad_6a4[8];
    void *m6ac;                     // +0x6ac
    void *m6b0;                     // +0x6b0
    unsigned char _pad_6b4[0x6c8 - 0x6b4];
    void *m6c8;                     // +0x6c8
    unsigned char _pad_6cc[0x6d8 - 0x6cc];
    void *m6d8;                     // +0x6d8
    void *m6dc;                     // +0x6dc
    unsigned char _pad_6e0[0x710 - 0x6e0];
    unsigned int m710;              // +0x710
    unsigned int m714;              // +0x714
    unsigned char _pad_718[0x768 - 0x718];
    signed char m768[8];            // +0x768
    unsigned char _pad_770[0xa00 - 0x770];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    unsigned char _pad_a04[0xa24 - 0xa04];
    int ma24;                       // +0xa24
};

extern "C" void Human_init(classEMNPC_EX *);
extern "C" void Human_motion_set_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_motion_play_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_EX *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_EX *);

extern "C" void em03_mot_set(void);
extern "C" void em03_play_mot(void);
extern "C" void em03_move(void);
extern "C" void em03_action_ex_entrypoint(void);
extern "C" void em03_attack_entrypoint(void);
extern "C" void em03_emc_preset_func(void);
extern "C" void em03_damage(void);
extern "C" void Em03_damage_set(void);
extern "C" void em03_die(void);
extern "C" void em03_fall(void);
extern "C" void em03_demo(void);
extern "C" void em03_dead_reaction_set(void);

void Em03_init(classEMNPC_CORE * pEm)
{
    pEm->m768[0] = 0;
    pEm->m768[1] = 1;
    pEm->m768[4] = 2;

    Human_init((classEMNPC_EX *)pEm);
    Human_motion_set_func_entry((classEMNPC_EX *)pEm, (void *)em03_mot_set);
    Human_motion_play_func_entry((classEMNPC_EX *)pEm, (void *)em03_play_mot);
    Human_each_move_func_entry((classEMNPC_EX *)pEm, (void *)em03_move);
    Human_action_ex_func_entry((classEMNPC_EX *)pEm, (void *)em03_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX *)pEm, (void *)em03_attack_entrypoint);
    preset_func_entry((classEM_CTRLCODE *)pEm->mpCtrl, (void *)em03_emc_preset_func);

    pEm->m69c = (void *)em03_damage;
    pEm->m6c8 = (void *)Em03_damage_set;
    pEm->m6a0 = (void *)em03_die;
    pEm->m6ac = (void *)em03_fall;
    pEm->m6b0 = (void *)em03_demo;

    pEm->m710 |= 0x1100010;
    pEm->m714 |= 2;
    pEm->ma24 = 101;

    Human_init_last((classEMNPC_EX *)pEm);

    pEm->m6dc = (void *)em03_dead_reaction_set;
}

#endif
