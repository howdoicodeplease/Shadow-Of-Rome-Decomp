// Recovered from em07.cpp: Em07_init at 0x2e9980, 336 bytes.
// big10 clean C

#ifndef RECOVERED_EM07_INIT_CPP
#define RECOVERED_EM07_INIT_CPP

// Recovered from em07.cpp: Em07_init at 0x2e9980.
#ifndef RECOVERED_Em07_init_CPP
#define RECOVERED_Em07_init_CPP

class classEM_CTRLCODE;

class classHIT {
public:
    unsigned char _pad_0[12];
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1();
    virtual void set(unsigned int no, unsigned int attr);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    float (*mpJoint)[4];            // +0xe0 (mModel+0x90)
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x430 - 0x220];
    classHIT mHit;                  // +0x430
    unsigned char _pad_43c[0x69c - 0x43c];
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[0x6bc - 0x6a4];
    void *mpAttack_check_func_adr;  // +0x6bc
    unsigned char _pad_6c0[8];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0xa00 - 0x6cc];
    classEM_CTRLCODE *mpCtrl;       // +0xa00
};

extern float DAT_00465ea0[4];
extern float DAT_00465eb0[4];

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_CORE *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_CORE *);
extern "C" void hit_init(classHIT *, classEMNPC_CORE *, int);
extern "C" void hit_work_set(classHIT *, int, int, int, float (*)[4], float (*)[4], float, float, int, float);
extern "C" void hit_work_set_mat(classHIT *, int, int, int, float (*)[4][4], float (*)[4], float (*)[4], float, float, int, float);

extern "C" void em07_mot_set(void);
extern "C" void em07_move(void);
extern "C" void func_2e9730(void);
extern "C" void em07_attack_entrypoint(void);
extern "C" void em07_emc_preset_func(void);
extern "C" void em07_attack_result_check(void);
extern "C" void em07_damage(void);
extern "C" void em07_damage_set(void);
extern "C" void Em07_die(void);

void Em07_init(classEMNPC_CORE *pEm)
{
    Human_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)em07_mot_set);
    Human_each_move_func_entry(pEm, (void *)em07_move);
    Human_action_ex_func_entry(pEm, (void *)func_2e9730);
    Human_attack_func_entry(pEm, (void *)em07_attack_entrypoint);
    preset_func_entry(pEm->mpCtrl, (void *)em07_emc_preset_func);

    pEm->mpAttack_check_func_adr = (void *)em07_attack_result_check;
    pEm->mpDamage_func_adr = (void *)em07_damage;
    pEm->mpDamage_set_func_adr = (void *)em07_damage_set;
    pEm->mpDie_func_adr = (void *)Em07_die;

    hit_init(&pEm->mHit, pEm, 2);
    hit_work_set(&pEm->mHit, 0, 1, (int)pEm, &pEm->mpJoint[3], &pEm->mpJoint[27], 50.0f, 50.0f, 4, 1.0f);
    hit_work_set_mat(&pEm->mHit, 1, 7, (int)pEm, (float (*)[4][4])&pEm->mpJoint[32], &DAT_00465ea0, &DAT_00465eb0, 50.0f, 50.0f, 4, 1.0f);
    pEm->mpMotion->set(48, 64);
    Human_init_last(pEm);
}

#endif

#endif
