// Recovered from em06.cpp: em06_action_guard at 0x2b36f0, 636 bytes.
// group3 clean C

#ifndef RECOVERED_EM06_ACTION_GUARD_CPP
#define RECOVERED_EM06_ACTION_GUARD_CPP

// em06_action_guard at 0x2b36f0, 636 bytes (em06.cpp).
// Guards against the target while it is attacking with a weapon whose
// attack flag bit 34 is on; otherwise the action ends at once. Step 0 plays
// the guard start motion on the target's side, step 1 switches to the guard
// hold motion when it ends, and step 2 sets the motion rate from how far
// the target is off to the side (512..1536 mapped to 0..1). The action ends
// when the hold motion ends.

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned int frame_no_get(unsigned int no);
};

struct ROUTE_INFO {
    unsigned char _pad_0[0x2c];
    signed char mGuard_on;         // +0x2c
};

class classCTRL {
public:
    unsigned char _pad_0[0x3a4];
    ROUTE_INFO *mpRoute;           // +0x3a4
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttack_flag;    // +0x4e8
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
};

class classCHARACTER {
public:
    void com_motion_rate_set(float rate, unsigned int mode);
};

class classEMNPC_EX : public classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                 // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                  // +0x240
    unsigned char _pad_244[0x4c9 - 0x244];
    signed char mGuard_flag;       // +0x4c9
    unsigned char _pad_4ca[0x510 - 0x4ca];
    float mMotion_rate;            // +0x510
    classOBJ_MODEL *mpTarget;      // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon;         // +0x51c
    unsigned char _pad_520[0x9a0 - 0x520];
    classCTRL *mpCtrl;             // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;      // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    unsigned char mAction_end;     // +0x698
};

short Dir_get(float x0, float z0, float x1, float z1);
int Dir_diff_get(int dir0, int dir1);

void em06_action_guard(classEMNPC_EX *pEm, classEM_CONTROLLER *pEmctrl)
{
    int diff;
    unsigned int mot0;
    unsigned int mot1;
    int rate;
    classWEAPON *pWep = pEm->mpWeapon;

    if (pEm->mpCtrl->mpRoute->mGuard_on == 0 || pWep == 0 ||
        (pWep->mAttack_flag & 0x400000000UL) == 0) {
        pEmctrl->mAction_end = 1;
        return;
    }
    pEm->mGuard_flag = 1;
    diff = Dir_diff_get(pEm->mDir_y, Dir_get(pEm->mPos[0], pEm->mPos[2], pEm->mpTarget->mPos[0], pEm->mpTarget->mPos[2]));
    switch (pEmctrl->mTask_rno1) {
    case 0:
        mot0 = 108;
        if (diff < 0) {
            mot1 = 109;
        } else {
            mot0 = 110;
            mot1 = 111;
        }
        pEm->mpMotion_spline->set(mot0 | 0x300, 80);
        pEm->mpMotion_spline->set(mot1 | 0x300 | (pEm->mpMotion_spline->frame_no_get(0) << 16), 0x402);
        pEmctrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion_spline->end_check(0)) {
            mot0 = 96;
            if (diff < 0) {
                mot1 = 97;
            } else {
                mot0 = 98;
                mot1 = 99;
            }
            pEm->mpMotion_spline->set(mot0 | 0x300, 80);
            pEm->mpMotion_spline->set(mot1 | 0x300 | (pEm->mpMotion_spline->frame_no_get(0) << 16), 0x402);
            pEmctrl->mTask_rno1++;
        }
    case 2:
        diff = (diff < 0) ? -diff : diff;
        if (diff < 0x200) {
            diff = 0x200;
        }
        if (diff > 0x600) {
            diff = 0x600;
        }
        rate = diff - 0x200;
        rate = (rate < 0) ? -rate : rate;
        pEm->mMotion_rate = (float)rate / 1024.0f;
        pEm->com_motion_rate_set(pEm->mMotion_rate, 2);
        if (pEm->mpMotion_spline->end_check(0)) {
            pEmctrl->mAction_end = 1;
        }
        break;
    }
    pEm->mSpd_x = 0.0f;
    pEm->mCondition |= 0x20000040;
}

#endif
