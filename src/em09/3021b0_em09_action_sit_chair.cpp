// Recovered from em09.cpp: em09_action_sit_chair at 0x3021b0, 412 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_SIT_CHAIR_CPP
#define RECOVERED_EM09_ACTION_SIT_CHAIR_CPP

// Recovered from em09.cpp: em09_action_sit_chair at 0x3021b0, 412 bytes.
// Sits on a chair: task type 0 plays the sit-down motion 0xac8 and waits for
// it to end before switching to the seated loop 0x5c9, type 1 starts seated
// (0xc9). Stays seated for the task's time (param +0x3c), then ends the action.

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mType;                // +0x39
    unsigned char _pad_3a[2];
    unsigned int mTime;                 // +0x3c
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
    unsigned char _pad_272[0x4cd - 0x272];
    unsigned char m4cd;                 // +0x4cd
    unsigned char _pad_4ce[0x730 - 0x4ce];
    signed char m730;                   // +0x730
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;       // +0x698
    unsigned char _pad_699[0xb54 - 0x699];
    EMC_TASK_PARAM *mpParam;            // +0xb54
};

extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_sit_chair(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition |= 1;
    pEm->m4cd = 1;
    pEm->m730 |= 6;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_motion_set(pEm);
        switch (pCtrl->mpParam->mType) {
        case 0:
            pEm->mpMotion->set(0xac8, 64);
            pCtrl->mTask_rno1 = 1;
            break;
        case 1:
            pEm->mpMotion->set(0xc9, 64);
            pCtrl->mTask_rno1 = 2;
            break;
        default:
            pCtrl->mTask_rno1 = 1;
            break;
        }
        thread_mask(pCtrl, 0);
        pEm->mTimer = pCtrl->mpParam->mTime;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0x5c9, 64);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        if (pEm->mTimer > 0 && --pEm->mTimer <= 0) {
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        break;
    }
}

#endif
