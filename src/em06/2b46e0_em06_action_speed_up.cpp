#ifndef RECOVERED_EM06_ACTION_SPEED_UP_CPP
#define RECOVERED_EM06_ACTION_SPEED_UP_CPP

// Recovered from em06.cpp: em06_action_speed_up at 0x2b46e0, 148 bytes.
// Switch on mTask_rno1: state 0 runs action_speed_up_core, then, when it
// succeeds, marks the action end, sets mCondition bit 0, requests the
// spline frame-add with (2560, 64) through the third virtual and bumps
// mTask_rno1.  State 1 and the default fall straight through to the
// epilogue.

class classEM_CONTROLLER;

class classMOTION_SPLINE {
public:
    virtual int check0();
    virtual int check1();
    virtual int frame_add_set(int frame, int blend);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;
};

int action_speed_up_core(classEMNPC_EX *pEm, classEM_CONTROLLER *pEmctrl);

void em06_action_speed_up(classEMNPC_EX *pEm, classEM_CONTROLLER *pEmctrl)
{
    switch (pEmctrl->mTask_rno1) {
    case 0:
        if (action_speed_up_core(pEm, pEmctrl) == 0)
            return;
        pEmctrl->mAction_end_flag = 1;
        pEm->mCondition |= 1;
        pEm->mpMotion_spline->frame_add_set(2560, 64);
        pEmctrl->mTask_rno1++;
        break;
    case 1:
        break;
    default:
        break;
    }
}

#endif
