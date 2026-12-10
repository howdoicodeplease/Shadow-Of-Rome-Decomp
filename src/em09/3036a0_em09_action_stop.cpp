// Recovered from em09.cpp: em09_action_stop at 0x3036a0, 368 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_STOP_CPP
#define RECOVERED_EM09_ACTION_STOP_CPP

// Recovered from em09.cpp: em09_action_stop at 0x3036a0, 368 bytes.
// Stands still for the task's time (param +0x3c). A walking enemy first
// finishes its step (motion 0x5b3 at frame 50, then 0xab4); anyone else
// goes straight to stance 0x14b4. The action ends when the timer runs out.

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x3c];
    unsigned int mTime;                 // +0x3c
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    unsigned int frame_no_get(unsigned int no);
    unsigned int motion_no_get(unsigned int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                       // +0x270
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

void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_stop(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mTimer = pCtrl->mpParam->mTime;
        if ((unsigned char)pEm->mpMotion->motion_no_get(0) == 1) {
            pCtrl->mTask_rno1 = 1;
        } else {
            pEm->mpMotion->set(0x14b4, 64);
            pCtrl->mTask_rno1 = 3;
        }
        break;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) == 50) {
            pEm->mpMotion->set(0x5b3, 64);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xab4, 64);
            pCtrl->mTask_rno1 = 3;
        }
        break;
    case 3:
        if (--pEm->mTimer == 0) {
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
