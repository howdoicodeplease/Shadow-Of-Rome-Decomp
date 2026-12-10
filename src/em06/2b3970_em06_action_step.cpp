// Recovered from em06.cpp: em06_action_step at 0x2b3970, 724 bytes.
// big10 clean C

#ifndef RECOVERED_EM06_ACTION_STEP_CPP
#define RECOVERED_EM06_ACTION_STEP_CPP

#include "include/vu0.h"
// em06_action_step  0x2b3970  (724 bytes)
// from em06.cpp.  Side step of the em06 chariot: picks the step direction
// (fixed, or away from the other chariot), plays the step motion with a
// sideways speed, and ends when the route distance moved reaches the limit
// or, with no limit, when the chariot is pushed by an object or the screen.

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct CTRL01_FREE {
    unsigned char _pad_0[0x14];
    class classCTRL * mpPair;              // +0x14
    unsigned char _pad_18[0x28 - 0x18];
    float mDist;                           // +0x28
};

class classCTRL {
public:
    unsigned char _pad_0[0x3a4];
    CTRL01_FREE * mpFree;                  // +0x3a4
};

struct EM06_FREE {
    classCTRL * mpCtrl;                    // +0x0
    float mBase_dist;                      // +0x4
    short mDir;                            // +0x8
    short _pad_a;
    float mStep_dist;                      // +0xc
    float mStep_spd;                       // +0x10
    short _pad_14;
    short mStep_type;                      // +0x16
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                          // +0x240
    unsigned char _pad_244[0x4c0 - 0x244];
    int mObj_adj_flag;                     // +0x4c0
    int mScr_adj_flag;                     // +0x4c4
    unsigned char _pad_4c8[5];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x9a0 - 0x4ce];
    EM06_FREE mEmnpc_free;                 // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;              // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;          // +0x698
};

void em06_action_step(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    int dir;
    EM06_FREE * pFree;
    classCTRL * pCtrl0;
    CTRL01_FREE * pCf0;
    float dist;
    classCTRL * pCtrl1;
    CTRL01_FREE * pCf1;

    dir = 0;
    pCf1 = 0;
    pCtrl0 = pEm->mEmnpc_free.mpCtrl;
    pCf0 = pCtrl0->mpFree;
    pCtrl1 = pCf0->mpPair;
    pFree = &pEm->mEmnpc_free;
    if (pCtrl1)
        pCf1 = pCtrl1->mpFree;
    switch (pEmctrl->mTask_rno1) {
    case 0:
        switch (pFree->mStep_type) {
        case 0:
            dir = 0;
            break;
        case 1:
            dir = 1;
            break;
        case 2:
            if (!pCtrl1) {
                pEm->mpMotion_spline->set(2560, 80);
                pEmctrl->mAction_end_flag = 1;
                return;
            }
            if (pCf1->mDist - pCf0->mDist < 0.0f)
                dir = 0;
            else
                dir = 1;
            break;
        }
        pFree->mBase_dist = pCf0->mDist;
        pFree->mDir = dir;
        if (!(pFree->mStep_spd <= 10.0f))
            pFree->mStep_spd = 10.0f;
        pEmctrl->mTask_rno1++;
    case 1:
        switch (pFree->mDir) {
        case 0:
            pEm->mpMotion_spline->set(1309, 64);
            pEm->mSpd_x = Vu0IntToFloat((int)pFree->mStep_spd) / 64.0f;
            pEm->mCondition |= 0x100;
            break;
        case 1:
            pEm->mpMotion_spline->set(1308, 64);
            pEm->mSpd_x = -Vu0IntToFloat(Vu0FloatToInt(pFree->mStep_spd)) / 64.0f;
            pEm->mCondition |= 0x80;
            break;
        }
        if (!(pFree->mStep_dist < 0.0f)) {
            dist = pCf0->mDist - pFree->mBase_dist;
            dist = dist < 0.0f ? -dist : dist;
            if (!(dist < Vu0IntToFloat(Vu0FloatToInt(pFree->mStep_dist))))
                pEmctrl->mAction_end_flag = 1;
        } else if ((pEm->mObj_adj_flag || pEm->mScr_adj_flag) && !pEm->mMuteki_flag) {
            pEmctrl->mAction_end_flag = 1;
        }
        break;
    }
    pEm->mCondition |= 0x40;
}

#endif
