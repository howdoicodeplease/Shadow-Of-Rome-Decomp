// Recovered from em06.cpp: em06_action_speed_ctrl at 0x2b4050, 1092 bytes.
// fable2 clean C

// Recovered from em06.cpp: em06_action_speed_ctrl at 0x2b4050, 1092 bytes.
// Keeps the horse at the speed the script asks for: compares the speed of the
// controlled character with the limit and speeds up, slows down or waits.

#ifndef RECOVERED_EM06_ACTION_SPEED_CTRL_CPP
#define RECOVERED_EM06_ACTION_SPEED_CTRL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;             // +0x34
};

struct CTRL_PARAM {
    unsigned char _pad_0[0x20];
    float mSpd_max;                 // +0x20
};

class classCTRL {
public:
    unsigned char _pad_0[0x248];
    float mSpd;                     // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    CTRL_PARAM * mpParam;           // +0x3a4
};

struct EM06_FREE {
    classCTRL * pCtrl;              // +0x00
    unsigned char _pad_4[0x10 - 4];
    float spd_rate;                 // +0x10
    unsigned char _pad_14[2];
    short spd_mode;                 // +0x16
    unsigned char _pad_18[0x22 - 0x18];
    unsigned char ride_flag;        // +0x22
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                   // +0x240
    unsigned char _pad_244[0x9a0 - 0x244];
    signed char mEmnpc_free[96];    // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    unsigned char _pad_634[0x698 - 0x634];
    signed char mAction_end_flag;   // +0x698
};

extern "C" int action_speed_up_core(classEMNPC_EX *, classEM_CONTROLLER *);

static inline void wait_motion_set(classEMNPC_EX * pEm, EM06_FREE * pFree)
{
    if (pFree->ride_flag) {
        pEm->mpMotion->motion_set(2805, 64);
    } else {
        pEm->mpMotion->motion_set(2560, 64);
    }
}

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
    pEm->mCondition |= 8;
    return 0;
}

void em06_action_speed_ctrl(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    EM06_FREE * pFree;
    classCTRL * pCtrl;
    float limit_spd;

    pFree = (EM06_FREE *)pEm->mEmnpc_free;
    pCtrl = pFree->pCtrl;
    limit_spd = pCtrl->mpParam->mSpd_max * (pFree->spd_rate / 100.0f);
    switch (pEmctrl->mTask_rno1) {
    case 0:
        pEmctrl->mTask_rno2 = 0;
        pEmctrl->mTask_rno3 = 0;
        wait_motion_set(pEm, pFree);
        switch (pFree->spd_mode) {
        case 0:
            if (pCtrl->mSpd < limit_spd) {
                pEmctrl->mTask_rno1 = 1;
            } else if (!(pCtrl->mSpd <= limit_spd)) {
                pEmctrl->mTask_rno1 = 3;
            } else {
                pEmctrl->mTask_rno1 = 2;
            }
            break;
        case 1:
            pEmctrl->mTask_rno1 = 1;
            break;
        case 2:
            pEmctrl->mTask_rno1 = 3;
            break;
        }
        break;
    case 1:
        if (!(pCtrl->mSpd < limit_spd)) {
            wait_motion_set(pEm, pFree);
            if (pFree->spd_mode == 0) {
                pEmctrl->mTask_rno1 = 2;
            } else {
                pEmctrl->mAction_end_flag = 1;
                pEmctrl->mTask_rno1 = 5;
            }
        } else if (action_speed_up_core(pEm, pEmctrl)) {
            pEmctrl->mTask_rno3 = 0;
            action_speed_up_core(pEm, pEmctrl);
        }
        break;
    case 2:
        if (pCtrl->mSpd < limit_spd) {
            pEmctrl->mTask_rno1 = 1;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        }
        break;
    case 3:
        if (pCtrl->mSpd <= limit_spd) {
            wait_motion_set(pEm, pFree);
            if (pFree->spd_mode == 0) {
                pEmctrl->mTask_rno1 = 4;
            } else {
                pEmctrl->mAction_end_flag = 1;
                pEmctrl->mTask_rno1 = 5;
            }
        } else if (speed_down(pEm, pEmctrl)) {
            pEmctrl->mTask_rno3 = 0;
            speed_down(pEm, pEmctrl);
        }
        break;
    case 4:
        if (!(pCtrl->mSpd <= limit_spd)) {
            pEmctrl->mTask_rno1 = 3;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        }
        if (pCtrl->mSpd < 0.9f * limit_spd) {
            pEmctrl->mTask_rno1 = 1;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        }
        break;
    case 5:
        break;
    }
    pEm->mCondition |= 1;
}

#endif
