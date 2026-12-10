// Recovered from em_human_func.cpp: Human_task_motion at 0x2510d0, 312 bytes.
// big10 clean C

#ifndef RECOVERED_HUMAN_TASK_MOTION_CPP
#define RECOVERED_HUMAN_TASK_MOTION_CPP

// Recovered from em_human_func.cpp: Human_task_motion at 0x2510d0.
#ifndef RECOVERED_Human_task_motion_CPP
#define RECOVERED_Human_task_motion_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1();
    virtual void set(unsigned int no, unsigned int attr);
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x50];
    unsigned int m50;               // +0x50
    unsigned int m54;               // +0x54
    short m58;                      // +0x58
    short m5a;                      // +0x5a
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x630];
    unsigned char m630;             // +0x630
    unsigned char _pad_631[3];
    signed char m634;               // +0x634
    unsigned char _pad_635[0x63d - 0x635];
    signed char m63d;               // +0x63d
    unsigned char _pad_63e[0xb54 - 0x63e];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
    unsigned char _pad_b58[0xb8f - 0xb58];
    signed char mb8f;               // +0xb8f
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long long mCondition;  // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0xa20 - 0x220];
    int ma20;                       // +0xa20
};

extern "C" void damage_arrow_regulate(classEMNPC_EX *);
extern "C" int Emc_env_com_motion_end_term_set(classEM_CONTROLLER *);
extern "C" int Emc_env_com_motion_end_term_check(classEM_CONTROLLER *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

static inline int task_motion_loop(classEM_CONTROLLER *pCtrl)
{
    return pCtrl->m634 != 0;
}

void Human_task_motion(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam = pCtrl->mpCurrent_param;

    pEm->mCondition |= 1;
    if (pCtrl->m63d) {
        pEm->ma20 = -1;
        pEm->mpMotion->set(pParam->m50 | pParam->m5a << 8 | pParam->m58 << 16, pParam->m54);
        pCtrl->m63d = 0;
    }
    switch (pCtrl->m630) {
    case 0:
        if (!task_motion_loop(pCtrl)) {
            break;
        }
        damage_arrow_regulate(pEm);
        pEm->ma20 = -1;
        Emc_env_com_motion_end_term_set(pCtrl);
        pEm->mpMotion->set(pParam->m50 | pParam->m5a << 8 | pParam->m58 << 16, pParam->m54);
        pCtrl->mb8f = 0;
        pCtrl->m630 = 1;
    case 1:
        Emc_env_com_motion_end_term_check(pCtrl);
        if (!task_motion_loop(pCtrl)) {
            frame_add_set(pEm->mpMotion, 0, 0);
        }
        break;
    }
}

#endif

#endif
