// Recovered from em06.cpp: em06_action_speed_down at 0x2b44a0, 284 bytes.
// em06_action_speed_down matched (group2)

#ifndef RECOVERED_EM06_ACTION_SPEED_DOWN_CPP
#define RECOVERED_EM06_ACTION_SPEED_DOWN_CPP

// em06_action_speed_down at 0x2b44a0 (em06.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;             // +0x34
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus;          // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                   // +0x240
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x630];
    unsigned char mTask_rno0;       // +0x630
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    unsigned char _pad_634[0x698 - 0x634];
    unsigned char m698;             // +0x698
};

static inline int speed_down(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    switch (pEmctrl->mTask_rno3) {
    case 0:
        pEm->mpMotion->motion_set(2562, 64);
        pEmctrl->mTask_rno3 = 1;
        break;
    case 1:
        if (pEm->mpMotion->motion_end_check(0)) {
            return 1;
        }
        break;
    }
    pEm->mpMotion->mAttr |= 8;
    pEm->mSpd_x = 0.0f;
    pEm->mStatus |= 8;
    return 0;
}

void em06_action_speed_down(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    switch (pEmctrl->mTask_rno1) {
    case 0:
        if (speed_down(pEm, pEmctrl)) {
            pEmctrl->m698 = 1;
            pEm->mpMotion->motion_set(2560, 64);
            pEmctrl->mTask_rno1++;
        }
        break;
    case 1:
        break;
    }
}

#endif
