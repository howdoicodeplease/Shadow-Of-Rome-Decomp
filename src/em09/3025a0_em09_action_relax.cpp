// Recovered from em09.cpp: em09_action_relax at 0x3025a0, 396 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_RELAX_CPP
#define RECOVERED_EM09_ACTION_RELAX_CPP

// Recovered from em09.cpp: em09_action_relax at 0x3025a0, 396 bytes.
// Relaxes: puts the weapon motion away and plays 0xace, then idles in 0x5cf
// for the task's time (param +0x3c), plays 0xad0 and ends the action when
// that motion ends. Keeps the alert flag (+0x775) set.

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
    unsigned char _pad_272[0x775 - 0x272];
    unsigned char mDoubt;               // +0x775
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
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_relax(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition |= 1;
    pEm->mDoubt = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_motion_set(pEm);
        pEm->mpMotion->set(0xace, 64);
        pEm->mTimer = pCtrl->mpParam->mTime;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0x5cf, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mTimer > 0 && --pEm->mTimer <= 0) {
            pEm->mpMotion->set(0xad0, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
