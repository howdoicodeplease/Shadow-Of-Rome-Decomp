// Recovered from em09.cpp: Em09_init at 0x304040, 288 bytes.
// written from retail in Em01_init's shape

// Recovered from em09.cpp: Em09_init at 0x304040, 288 bytes.
// Base human init for em09: registers the motion/action/attack entries,
// installs the em09 per-state function pointers and sets its flags.

#ifndef RECOVERED_EM09_INIT_CPP
#define RECOVERED_EM09_INIT_CPP

class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE;

class classEM_PARTS {
public:
    unsigned char _pad_0[0x1e8];
    float m1e8;                     // +0x1e8
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x02
    unsigned char _pad_3[0x21c - 3];
    classEM_PARTS *m21c;            // +0x21c
    unsigned char _pad_220[0x4ce - 0x220];
    unsigned char m4ce;             // +0x4ce
    unsigned char _pad_4cf[0x69c - 0x4cf];
    void *m69c;                     // +0x69c
    unsigned char _pad_6a0[0x6ac - 0x6a0];
    void *m6ac;                     // +0x6ac
    unsigned char _pad_6b0[0x6c8 - 0x6b0];
    void *m6c8;                     // +0x6c8
    unsigned char _pad_6cc[0x6d0 - 0x6cc];
    void *m6d0;                     // +0x6d0
    void *m6d4;                     // +0x6d4
    unsigned char _pad_6d8[0x710 - 0x6d8];
    unsigned int m710;              // +0x710
    unsigned int m714;              // +0x714
    unsigned char _pad_718[0x7dc - 0x718];
    float m7dc;                     // +0x7dc
    unsigned char _pad_7e0[0xa00 - 0x7e0];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

extern "C" void Human_init(classEMNPC_EX *);
extern "C" void Human_motion_set_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_EX *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_EX *);

extern "C" void em09_mot_set(void);
extern "C" void em09_move(void);
extern "C" void em09_action_ex_entrypoint(void);
extern "C" void em09_attack_entrypoint(void);
extern "C" void em09_emc_preset_func(void);
extern "C" void em09_damage(void);
extern "C" void em09_damage_set(void);
extern "C" void em09_fall(void);
extern "C" void em09_model_ctrl(void);
extern "C" void em09_cloth_change(void);

void Em09_init(classEMNPC_CORE * pEm)
{
    Human_init((classEMNPC_EX *)pEm);
    Human_motion_set_func_entry((classEMNPC_EX *)pEm, (void *)em09_mot_set);
    Human_each_move_func_entry((classEMNPC_EX *)pEm, (void *)em09_move);
    Human_action_ex_func_entry((classEMNPC_EX *)pEm, (void *)em09_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX *)pEm, (void *)em09_attack_entrypoint);
    preset_func_entry((classEM_CTRLCODE *)pEm->mpCtrl, (void *)em09_emc_preset_func);

    pEm->m69c = (void *)em09_damage;
    pEm->m6c8 = (void *)em09_damage_set;
    pEm->m6ac = (void *)em09_fall;

    pEm->m710 |= 0x4003680;
    pEm->m714 |= 0x80;
    pEm->m710 &= ~0x80000;

    pEm->m6d0 = (void *)em09_model_ctrl;
    pEm->m6d4 = (void *)em09_cloth_change;

    pEm->m4ce = 9;
    if (pEm->m2 == 12) {
        pEm->m4ce = 12;
        pEm->m21c->m1e8 = -150.0f;
    }
    pEm->m7dc = 0.5f;

    Human_init_last((classEMNPC_EX *)pEm);
}

#endif
