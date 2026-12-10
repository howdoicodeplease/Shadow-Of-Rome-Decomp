// Recovered from em01.cpp: Em01_init at 0x1b0180, 352 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from em01.cpp: Em01_init at 0x1b0180, 352 bytes.
// Base human init for em01: registers the motion/action/attack entries and
// Verified byte-exact (0 words, 352/352 bytes) 2026-12-05. Not registered.
// Build: gp 0x4b8a70; DAT_004b0b38=0x4b0b38 in .sdata; defsyms for the
// Human_* entries plus em01 targets (0x1aaa70 etc., not 0x1baa70).
// installs the em01 per-state function pointers.

#ifndef RECOVERED_EM01_INIT_CPP
#define RECOVERED_EM01_INIT_CPP

class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x664];
    short m664;                     // +0x664
    short m666;                     // +0x666
    unsigned char _pad_668[0x814 - 0x668];
    void *m814;                     // +0x814
    unsigned char _pad_818[0xba6 - 0x818];
    short mba6;                     // +0xba6
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x69c];
    void *m69c;                     // +0x69c
    void *m6a0;                     // +0x6a0
    unsigned char _pad_6a4[4];
    void *m6a8;                     // +0x6a8
    void *m6ac;                     // +0x6ac
    void *m6b0;                     // +0x6b0
    unsigned char _pad_6b4[0x6c8 - 0x6b4];
    void *m6c8;                     // +0x6c8
    unsigned char _pad_6cc[4];
    void *m6d0;                     // +0x6d0
    unsigned char _pad_6d4[4];
    void *m6d8;                     // +0x6d8
    void *m6dc;                     // +0x6dc
    unsigned char _pad_6e0[0x710 - 0x6e0];
    unsigned int m710;              // +0x710
    unsigned int m714;              // +0x714
    unsigned char _pad_718[0x768 - 0x718];
    signed char m768[8];            // +0x768
    unsigned char _pad_770[0xa00 - 0x770];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    short m30;                      // +0x30
    short m32;                      // +0x32
    short m34;                      // +0x34
};

extern unsigned char DAT_004b0b38 __attribute__((section(".sdata")));

extern "C" void Human_init(classEMNPC_EX *);
extern "C" void Human_motion_set_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_motion_play_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_EX *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_EX *);

extern "C" void em01_mot_set(void);
extern "C" void em01_play_mot(void);
extern "C" void em01_move(void);
extern "C" void em01_action_ex_entrypoint(void);
extern "C" void em01_attack_entrypoint(void);
extern "C" void Em01_emc_preset_func(void);
extern "C" void Em01_damage(void);
extern "C" void Em01_damage_set(void);
extern "C" void Em01_die(void);
extern "C" void em01_fall(void);
extern "C" void em01_demo(void);
extern "C" void func_1a91b0(void);
extern "C" void em01_model_ctrl(void);
extern "C" void Em01_pushed_check(void);
extern "C" void em01_dead_reaction_set(void);

void Em01_init(classEMNPC_CORE * pEm)
{
    classEMNPC_EX * pEm01;
    classEM_CONTROLLER * pCtrl;

    pEm01 = (classEMNPC_EX *)((char *)pEm + 0x9a0);

    pEm->m768[0] = 0;
    pEm->m768[1] = 1;
    pEm->m768[4] = 2;

    Human_init((classEMNPC_EX *)pEm);
    Human_motion_set_func_entry((classEMNPC_EX *)pEm, (void *)em01_mot_set);
    Human_motion_play_func_entry((classEMNPC_EX *)pEm, (void *)em01_play_mot);
    Human_each_move_func_entry((classEMNPC_EX *)pEm, (void *)em01_move);
    Human_action_ex_func_entry((classEMNPC_EX *)pEm, (void *)em01_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX *)pEm, (void *)em01_attack_entrypoint);

    pCtrl = pEm->mpCtrl;
    preset_func_entry((classEM_CTRLCODE *)pCtrl, (void *)Em01_emc_preset_func);

    pEm->m69c = (void *)Em01_damage;
    pEm->m6c8 = (void *)Em01_damage_set;
    pEm->m6a0 = (void *)Em01_die;
    pEm->m6ac = (void *)em01_fall;
    pEm->m6b0 = (void *)em01_demo;
    pEm->m6a8 = (void *)func_1a91b0;
    pEm->m6d0 = (void *)em01_model_ctrl;
    pEm->m6d8 = (void *)Em01_pushed_check;

    pEm->m710 |= 0x1100000;
    pEm->m714 |= 2;

    Human_init_last((classEMNPC_EX *)pEm);

    pCtrl = pEm->mpCtrl;
    if (pCtrl != 0) {
        pCtrl->m814 = (void *)&DAT_004b0b38;
    }

    pEm->m6dc = (void *)em01_dead_reaction_set;

    pEm01->m30 = pCtrl->m664;
    pEm01->m32 = pCtrl->m666;
    pEm01->m34 = pCtrl->mba6;
}

#endif
