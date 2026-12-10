// Recovered from em06.cpp: em06_action_target_approach at 0x2b3c50, 1016 bytes.
// em06_action_target_approach

#ifndef RECOVERED_EM06_ACTION_TARGET_APPROACH_CPP
#define RECOVERED_EM06_ACTION_TARGET_APPROACH_CPP

class classMODEL;
class classRACE_ROUTE;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;                    // +0x34
};

struct CTRL01_FREE {
    unsigned char _pad_0[0x20];
    float mSpd_max;                        // +0x20
    unsigned char _pad_24[4];
    float mDist;                           // +0x28
};

class classCTRL {
public:
    unsigned char _pad_0[0x50];
    unsigned char mModel[0x40];            // +0x50
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0x248 - 0xa0];
    float mSpd;                            // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    CTRL01_FREE * mpFree;                  // +0x3a4
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                          // +0x240
    unsigned char _pad_244[0x514 - 0x244];
    classCTRL * mpTarget;                  // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    classCTRL * mpCtrl;                    // +0x9a0 (mEmnpc_free)
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;              // +0x631
    unsigned char mTask_rno2;              // +0x632
    unsigned char mTask_rno3;              // +0x633
    unsigned char _pad_634[0x698 - 0x634];
    signed char mAction_end_flag;          // +0x698
};

extern int DAT_00545210;

extern "C" int Ctrl01_route_location_calc(classMODEL *, classMODEL *, int, int);
extern "C" int action_speed_up_core(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" float near_dist_calc(classRACE_ROUTE *, float *);
extern "C" float sqrtf(float);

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

void em06_action_target_approach(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    int loc;
    classCTRL * pObj;
    classCTRL * pCtrl;
    CTRL01_FREE * pCf;
    int spd_ctrl_flag;
    float tg_spd;
    float dist;

    pCtrl = pEm->mpCtrl;
    pObj = pEm->mpTarget;
    pCf = pCtrl->mpFree;
    if (!pObj) {
        pEm->mpMotion_spline->set(2560, 80);
        pEmctrl->mAction_end_flag = 1;
        return;
    }
    loc = Ctrl01_route_location_calc((classMODEL *)pCtrl->mModel, (classMODEL *)pObj->mModel, 0, 0);
    tg_spd = pObj->mSpd > 0.3f * pCf->mSpd_max ? pObj->mSpd : 0.3f * pCf->mSpd_max;
    switch (pEmctrl->mTask_rno1) {
    case 0:
        spd_ctrl_flag = 0;
        if (loc > 0) {
            pEmctrl->mTask_rno1 = 1;
            spd_ctrl_flag = 1;
        }
        if (loc < 0 &&
            !(sqrtf((pObj->mPos[0] - pEm->mPos[0]) * (pObj->mPos[0] - pEm->mPos[0]) +
                    (pObj->mPos[2] - pEm->mPos[2]) * (pObj->mPos[2] - pEm->mPos[2])) <= 200.0f) &&
            !(pCtrl->mSpd < tg_spd)) {
            spd_ctrl_flag = 1;
            pEmctrl->mTask_rno1 = 2;
        }
        if (!spd_ctrl_flag) {
            pEm->mpMotion_spline->set(2560, 80);
            break;
        }
    case 1:
        if (action_speed_up_core(pEm, pEmctrl)) {
            pEmctrl->mTask_rno3 = 0;
            if (loc > 0) {
                action_speed_up_core(pEm, pEmctrl);
            } else {
                pEmctrl->mTask_rno1 = 0;
            }
        }
        break;
    case 2:
        if (em2f_stop_motion(pEm, pEmctrl)) {
            pEmctrl->mTask_rno3 = 0;
            if (loc < 0 &&
                !(sqrtf((pObj->mPos[0] - pEm->mPos[0]) * (pObj->mPos[0] - pEm->mPos[0]) +
                        (pObj->mPos[2] - pEm->mPos[2]) * (pObj->mPos[2] - pEm->mPos[2])) <= 200.0f) &&
                !(pCtrl->mSpd < tg_spd)) {
                em2f_stop_motion(pEm, pEmctrl);
            } else {
                pEmctrl->mTask_rno1 = 0;
            }
        }
        break;
    }
    dist = near_dist_calc((classRACE_ROUTE *)&DAT_00545210, pObj->mPos) - pCf->mDist;
    if (!((dist < 0.0f ? -dist : dist) <= 350.0f)) {
        float add;

        if (!(dist <= 0.0f)) {
            add = 10.0f;
        } else {
            add = -10.0f;
        }
        pCf->mDist += add;
    }
    pEm->mCondition |= 1;
}

#endif
