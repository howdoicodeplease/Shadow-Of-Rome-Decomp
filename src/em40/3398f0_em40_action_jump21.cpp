// Recovered from em40.cpp: em40_action_jump21 at 0x3398f0, 424 bytes.
// em40 jump landing; dir assigned inside the && condition (no != 0) gives retail's double sign-extend

// em40_action_jump21  0x3398f0  (424 bytes)
// Em40 jump, landing phase: applies gravity, holds the motion frame and, once
// on the ground, picks the landing motion (a turn left or right toward the
// target when the controller is set for it).

#ifndef RECOVERED_EM40_ACTION_JUMP21_CPP
#define RECOVERED_EM40_ACTION_JUMP21_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;             // +0x34
    void frame_add_set(int frame, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mRadius_type;     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x4c8 - 0x250];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x71d - 0x4c9];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x750 - 0x71e];
    short mNeck_adj_flag;           // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classCHARACTER *mpTarget;       // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpParam;        // +0xb54
};

extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" int Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);

void em40_action_jump21(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr;
    short dir;

    pChr = pCtrl->mpTarget;
    pEm->mSpd[1] -= 1.0f;
    Pos_set((classOBJ_MODEL *)pEm, 0.0f, pEm->mSpd[1], pEm->mSpd[2]);
    if (pEm->mpMotion->end_check(0)) {
        pEm->mpMotion->frame_add_set(0, 0);
    }
    if (pEm->mJump_flag == 0) {
        pCtrl->mTask_rno1++;
        if (pEm->mAttack_hit_flag & 0x30) {
            pEm->mpMotion->mot_set(0x7010f, 64);
        } else if (pChr != 0 && pCtrl->mpParam->mRadius_type == 1
                   && (dir = Dir_ck(pEm->mB2, Dir_get(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]), 1024))) {
            pEm->mpMotion->mot_set((dir > 0 ? 22 : 21) | 0x30100, 64);
            pEm->mNeck_adj_flag = 1;
        } else {
            pEm->mpMotion->mot_set(0x70144, 64);
        }
    } else {
        pEm->mpMotion->mFlag |= 8;
    }
}

#endif
