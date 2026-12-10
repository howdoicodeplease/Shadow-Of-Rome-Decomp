// Recovered from em03.cpp: em35_action_event_motion at 0x34e9f0, 196 bytes.
// int local for the u8 action type

// Recovered from em03.cpp: em35_action_event_motion at 0x34e9f0, 196 bytes.
// State 0 sets weapon motion (4, 109) and plays the event frame from the
// table at 0x46fd50 indexed by the action type; state 1 runs the motion.

#ifndef RECOVERED_EM35_ACTION_EVENT_MOTION_CPP
#define RECOVERED_EM35_ACTION_EVENT_MOTION_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
};
struct EM_ACTION_DATA {
    char pad0[0x39];
    unsigned char m39;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0xb54 - 0x632];
    EM_ACTION_DATA *mpAction;
};
extern unsigned int DAT_0046fd50[];
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);

void em35_action_event_motion(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int type = pCtrl->mpAction->m39;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 4, 109);
        pEm->mpMotion->frame_add_set(DAT_0046fd50[type] | 0xa00, 64);
        pCtrl->mTask_rno1++;
    case 1:
        pEm->mpMotion->v1(0);
        break;
    }
    pEm->m20 |= 1;
}

#endif
