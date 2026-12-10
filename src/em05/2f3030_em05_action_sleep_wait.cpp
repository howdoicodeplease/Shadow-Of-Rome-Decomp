// Recovered from em05.cpp: em05_action_sleep_wait at 0x2f3030, 236 bytes.
// big10 clean C

// Recovered from em05.cpp: em05_action_sleep_wait at 0x2f3030, 236 bytes.
// em05 sleeps: plays the sleep pose chosen by the task parameter, and
// snores (a sound) every 292 frames through a shared timer.

#ifndef RECOVERED_EM05_ACTION_SLEEP_WAIT_CPP
#define RECOVERED_EM05_ACTION_SLEEP_WAIT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
struct EMC_TASK_PARAM {
    char pad0[0x39];
    unsigned char m39;              // +0x39
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0xb54 - 0x632];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};
class classEMNPC_EX {
public:
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
    char pad0b[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pad1[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x750 - 0x220];
    short m750;
};

extern unsigned short DAT_004b1dc8 __attribute__((section(".sdata")));

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void em05_action_sleep_wait(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition2 |= 0x200000008;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        com_wep_ex_motion_set(pEm, 4, 41);
        pEm->mpMotion->frame_add_set(pCtrl->mpCurrent_param->m39 + 239, 64);
        pCtrl->mTask_rno1 = 1;
        DAT_004b1dc8 = 1;
    case 1:
        DAT_004b1dc8--;
        if (DAT_004b1dc8 == 0) {
            se_call(0x2b05090b, pEm, pEm->mPos, 0, 0, 0);
            DAT_004b1dc8 = 292;
        }
        break;
    }
}

#endif
