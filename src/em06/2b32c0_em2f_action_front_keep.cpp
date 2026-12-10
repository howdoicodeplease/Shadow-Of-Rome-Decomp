// Recovered from em06.cpp: em2f_action_front_keep at 0x2b32c0, 696 bytes.
// em2f_action_front_keep

#ifndef RECOVERED_EM2F_ACTION_FRONT_KEEP_CPP
#define RECOVERED_EM2F_ACTION_FRONT_KEEP_CPP

// Recovered from em06.cpp: em2f_action_front_keep at 0x2b32c0, 696 bytes.
// A racing enemy keeping ahead of the leader (DAT_004b1d80). From how far
// ahead along the route it is, it picks a level and the speed rate it
// needs; when too slow it speeds up and then holds for 15 frames. When far
// ahead and the leader is faster, it stops (stop motion, speed cleared) and
// waits 60 frames once the motion ends. (Both of the last two distance
// thresholds are 1000, so level 3 never happens.)

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;                    // +0x34
};

struct ROUTE_POS {
    unsigned char _pad_0[0x68];
    float mDist;                           // +0x68
};

class classCTRL {
public:
    unsigned char _pad_0[0x248];
    float mSpd;                            // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    ROUTE_POS * mpRoute;                   // +0x3a4
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                          // +0x240
    unsigned char _pad_244[0x272 - 0x244];
    short mTimer1;                         // +0x272
    unsigned char _pad_274[0x9a0 - 0x274];
    classCTRL * mpCtrl;                    // +0x9a0 (mEmnpc_free)
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;              // +0x631
    unsigned char mTask_rno2;              // +0x632
    unsigned char mTask_rno3;              // +0x633
};

extern classCTRL * DAT_004b1d80 __attribute__((section(".sdata")));
// Speed rate needed to keep up, by distance level.
extern float DAT_00465640[5];

extern "C" int action_speed_up_core(classEMNPC_EX *, classEM_CONTROLLER *);

static inline int em2f_stop_motion(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    switch (pEmctrl->mTask_rno3) {
    case 0:
        pEm->mpMotion_spline->set(2562, 64);
        pEmctrl->mTask_rno3 = 1;
        break;
    case 1:
        if (pEm->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pEm->mpMotion_spline->mAttr |= 8;
    pEm->mSpd_x = 0.0f;
    pEm->mCondition |= 8;
    return 0;
}

void em2f_action_front_keep(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    classCTRL * pCtrl = pEm->mpCtrl;
    float dist_dif = pCtrl->mpRoute->mDist - DAT_004b1d80->mpRoute->mDist;
    unsigned int dist_lev;

    switch (pEmctrl->mTask_rno1) {
    case 0:
        if (!(dist_dif <= 3000.0f)) {
            dist_lev = 0;
        } else if (!(dist_dif <= 2000.0f)) {
            dist_lev = 1;
        } else if (!(dist_dif <= 1000.0f)) {
            dist_lev = 2;
        } else if (!(dist_dif <= 1000.0f)) {
            dist_lev = 3;
        } else {
            dist_lev = 4;
        }
        if (pCtrl->mSpd < DAT_004b1d80->mSpd * DAT_00465640[dist_lev] || pCtrl->mSpd < 20.0f) {
            pEmctrl->mTask_rno1 = 1;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        } else if (!dist_lev && !(DAT_004b1d80->mSpd <= 25.0f) && !(pCtrl->mSpd <= DAT_004b1d80->mSpd)) {
            pEmctrl->mTask_rno1 = 3;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        }
        break;
    case 1:
        if (action_speed_up_core(pEm, pEmctrl)) {
            pEm->mTimer1 = 15;
            pEmctrl->mTask_rno1 = 0;
        }
        break;
    case 2:
        if (--pEm->mTimer1 <= 0) {
            pEmctrl->mTask_rno1 = 0;
            pEmctrl->mTask_rno2 = 0;
            pEmctrl->mTask_rno3 = 0;
        }
        break;
    case 3:
        if (em2f_stop_motion(pEm, pEmctrl)) {
            pEm->mTimer1 = 60;
            pEmctrl->mTask_rno1 = 4;
        }
        break;
    case 4:
        if (--pEm->mTimer1 <= 0) {
            pEmctrl->mTask_rno1 = 0;
        }
        break;
    case 5:
        break;
    }
    pEm->mCondition |= 1;
}

#endif
