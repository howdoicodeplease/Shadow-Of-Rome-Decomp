// Recovered from em09.cpp: em09_action_sword_put at 0x303310, 364 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_SWORD_PUT_CPP
#define RECOVERED_EM09_ACTION_SWORD_PUT_CPP

// Recovered from em09.cpp: em09_action_sword_put at 0x303310, 364 bytes.
// Puts the sword away: with no weapon it just returns to stance motion
// 0xa00 and ends (state 3). Otherwise it plays the put-away motion, drops
// the weapon (status 13) before frame 25, and when the motion ends goes
// back to stance and ends the action.

class classWEAPON {
public:
    void status_set(int status);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    unsigned int frame_no_get(unsigned int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon;              // +0x51c
    unsigned char _pad_520[0x750 - 0x520];
    short m750;                         // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;       // +0x698
};

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_sword_put(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        if (pEm->mpWeapon == 0) {
            pEm->mpMotion->set(0xa00, 64);
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1 = 3;
            return;
        }
        com_wep_ex_motion_set(pEm, 4, 80);
        pEm->mpMotion->set(0xfff0ab0, 192);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) < 25) {
            pEm->mpWeapon->status_set(13);
            pEm->mpWeapon = 0;
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xa00, 64);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
