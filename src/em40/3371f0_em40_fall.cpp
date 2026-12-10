// Recovered from em40.cpp: em40_fall at 0x3371f0, 508 bytes.
// group3 clean C

// em40_fall at 0x3371f0 (em40.cpp).
// Em40 knocked into the air: launch along a trajectory, fall under gravity,
// then land and resume the controller.

#ifndef RECOVERED_EM40_FALL_CPP
#define RECOVERED_EM40_FALL_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

class classOBJ_MODEL;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x60 - 0x17];
    sceVu0FMATRIX mMatrix;          // +0x60
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x4c8 - 0x250];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x750 - 0x4c9];
    short mNeck_adj_flag;           // +0x750
    unsigned char _pad_752[0xa00 - 0x752];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void em40_calc_trajectory(float *, float *, float *, int, float, float, float);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void damage_quit(void *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void em40_fall(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;
    sceVu0FVECTOR tpos;

    pCtrl = pEm->mpController_adr;
    switch (pEm->mRno2) {
    case 0:
        Human_damage_set_prepare(pEm);
        tpos[2] = 500.0f;
        tpos[3] = 1.0f;
        tpos[1] = 0.0f;
        tpos[0] = 0.0f;
        sceVu0ApplyMatrix(tpos, pEm->mMatrix, tpos);
        em40_calc_trajectory(pEm->mSpd, pEm->mMatrix[3], tpos, 25, 1.0f, 100.0f, 600.0f);
        pEm->mpMotion->mot_set(1294, 0);
        pEm->mNeck_adj_flag = 1;
        motion_adj_neck_dir(pEm, 10);
        pEm->mNeck_adj_flag = 0;
        pEm->mJump_flag = 1;
        pCtrl->mTask_rno1 = 0;
        pCtrl->mTask_rno3 = 0;
        pEm->mRno2++;
    case 1:
        switch (pCtrl->mTask_rno1) {
        case 0:
            pEm->mSpd[1] -= 1.0f;
            Pos_set((classOBJ_MODEL *)pEm, 0.0f, pEm->mSpd[1], pEm->mSpd[2]);
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
            }
            if (!pEm->mJump_flag) {
                pEm->mpMotion->mot_set(0x4010f, 64);
                pCtrl->mTask_rno1++;
            } else {
                pEm->mpMotion->mFlag |= 8;
            }
            break;
        case 1:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                damage_quit(pEm, 1);
                ctrl_resume(pCtrl);
            }
            break;
        }
        break;
    }
}

#endif
