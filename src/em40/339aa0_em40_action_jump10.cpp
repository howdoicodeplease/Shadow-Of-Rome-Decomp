// Recovered from em40.cpp: em40_action_jump10 at 0x339aa0, 436 bytes.
// em40 jump take-off; Vu0IntToFloat (vu0.h) for the jump length, which also stops the 1.0f CSE and movz

// em40_action_jump10  0x339aa0  (436 bytes)
// Em40 jump, take-off: homes on the target during the run-up and, when the
// run-up motion ends, launches a jump toward a point ahead (the configured
// distance, or 400) and advances the controller task.

#ifndef RECOVERED_EM40_ACTION_JUMP10_CPP
#define RECOVERED_EM40_ACTION_JUMP10_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    int motion_no_get(unsigned int no);
};

class classCHARACTER;

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mRadius_type;     // +0x39
    unsigned char _pad_3a[2];
    int mJump_len;                  // +0x3c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x60];
    sceVu0FMATRIX mMatrix;          // +0x60
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x4c8 - 0x250];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x750 - 0x4c9];
    short mNeck_adj_flag;           // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    unsigned char _pad_634[0x69c - 0x634];
    classCHARACTER *mpTarget;       // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpParam;        // +0xb54
};

extern "C" void em_com_attack_horming(void *, void *, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void em40_calc_trajectory(float *, float *, float *, int, float, float, float);

void em40_action_jump10(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl, int flag)
{
    classCHARACTER *pChr;
    sceVu0FVECTOR tpos;
    unsigned int mot;

    pChr = pCtrl->mpTarget;
    if (pChr && (unsigned char)pEm->mpMotion->motion_no_get(0) == 50) {
        em_com_attack_horming(pEm, pChr, 128);
    }
    if (pEm->mpMotion->end_check(0)) {
        switch (pCtrl->mpParam->mRadius_type) {
        case 0:
            tpos[1] = 0.0f;
            tpos[0] = 0.0f;
            tpos[2] = Vu0IntToFloat(pCtrl->mpParam->mJump_len);
            tpos[3] = 1.0f;
            sceVu0ApplyMatrix(tpos, pEm->mMatrix, tpos);
            break;
        case 1:
        default:
            tpos[2] = 400.0f;
            tpos[3] = 1.0f;
            tpos[1] = 0.0f;
            tpos[0] = 0.0f;
            sceVu0ApplyMatrix(tpos, pEm->mMatrix, tpos);
            break;
        }
        em40_calc_trajectory(pEm->mSpd, pEm->mMatrix[3], tpos, 25, 1.0f, 100.0f, 600.0f);
        if (flag) {
            mot = 55;
        } else {
            mot = 14;
        }
        pEm->mpMotion->mot_set(mot | 0x500, 0);
        pEm->mNeck_adj_flag = 1;
        motion_adj_neck_dir(pEm, 10);
        pEm->mNeck_adj_flag = 0;
        pEm->mJump_flag = 1;
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno3 = 0;
    }
}

#endif
