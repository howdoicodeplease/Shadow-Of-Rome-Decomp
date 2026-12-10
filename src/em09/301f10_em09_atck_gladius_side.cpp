// Recovered from em09.cpp: em09_atck_gladius_side at 0x301f10, 388 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ATCK_GLADIUS_SIDE_CPP
#define RECOVERED_EM09_ATCK_GLADIUS_SIDE_CPP

// Recovered from em09.cpp: em09_atck_gladius_side at 0x301f10, 388 bytes.
// Side swing with the gladius: without a weapon it drops to stance and ends.
// Otherwise it plays 0xa6f (blended in for attack ids 0x80-0x8f), returns to
// stance when the swing ends, and homes on the target every frame (attack id
// 0x92 homes on the second target).

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x38];
    unsigned char mAttack;              // +0x38
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    unsigned int frame_no_get(unsigned int no);
    void frame_add_set(int frame, unsigned int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                       // +0x270
    unsigned char _pad_272[0x51c - 0x272];
    void *mpWeapon;                     // +0x51c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;       // +0x698
    unsigned char _pad_699[0x69c - 0x699];
    void *mpTarget;                     // +0x69c
    unsigned char _pad_6a0[0x6e4 - 0x6a0];
    void *mpTarget2;                    // +0x6e4
    unsigned char _pad_6e8[0xb54 - 0x6e8];
    EMC_TASK_PARAM *mpParam;            // +0xb54
};

extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_atck_gladius_side(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int blend;

    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        pCtrl->mAction_end_flag = 1;
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 1);
        com_wep_ex_motion_set(pEm, 0, 0);
        blend = 0;
        if (pCtrl->mpParam->mAttack - 0x80 < 0x10) {
            blend = 64;
        }
        pEm->mpMotion->set(0xa6f, blend);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            Human_motion_set(pEm, 10, 15, 64);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    com_attack_param_set(pEm);
    if (pCtrl->mpParam->mAttack - 0x80 == 0x12) {
        em_com_attack_horming(pEm, pCtrl->mpTarget2, 64);
    } else {
        em_com_attack_horming(pEm, pCtrl->mpTarget, 64);
    }
}

#endif
