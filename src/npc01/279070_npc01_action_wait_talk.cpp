#ifndef RECOVERED_NPC01_ACTION_WAIT_TALK_CPP
#define RECOVERED_NPC01_ACTION_WAIT_TALK_CPP

// Recovered from npc01.cpp: npc01_action_wait_talk at 0x279070, 172 bytes.
// State 0 requests the frame 0xa00 | (task byte +0x39 ? 0x41 : 0x40) with
// blend 64 and advances the state, then falls into state 1; state 1 probes
// the spline check and sets the +0x698 flag on success.  State 2 is an
// explicit empty case, so MWCC tests it first.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int check1(int mode);
    virtual void frame_add_set(int frame, int blend);
};

class EMC_TASK_PARAM {
public:
    char pad0[0x39];
    unsigned char m39;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mState;
    char pad1[0x698 - 0x632];
    unsigned char m698;
    char pad2[0xb54 - 0x699];
    EMC_TASK_PARAM *mpParam;
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion_spline;
};

void npc01_action_wait_talk(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mState) {
    case 0:
        pNpc->mpMotion_spline->frame_add_set(
            0xa00 | ((pCtrl->mpParam->m39 != 0) ? 65 : 64), 64);
        pCtrl->mState++;
    case 1:
        if (pNpc->mpMotion_spline->check1(0) != 0)
            pCtrl->m698 = 1;
        break;
    case 2:
    default:
        break;
    }
}

#endif
