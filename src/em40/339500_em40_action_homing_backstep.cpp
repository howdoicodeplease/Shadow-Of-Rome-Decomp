// Recovered from em40.cpp: em40_action_homing_backstep at 0x339500, 364 bytes.
// back away from the target

// Recovered from em40.cpp: em40_action_homing_backstep at 0x339500, 364 bytes.
// Backs away from the target: state 0 starts motion 1296 and frees the
// neck; state 1 steps 6 units a frame directly away from the target until
// the motion ends, then hands control back.  It keeps facing the target.

#ifndef RECOVERED_EM40_ACTION_HOMING_BACKSTEP_CPP
#define RECOVERED_EM40_ACTION_HOMING_BACKSTEP_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classCHARACTER {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    char pad1b[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x750 - 0x220];
    short m750;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    classCHARACTER *mpCharacter_target;
};

extern "C" void func_1b6e60(void *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_253ba0(void *, void *);
extern "C" void em_com_attack_horming(void *, void *, int);
short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
void Vu0_make_matrix_Y(float (*m)[4], short rot);

void em40_action_homing_backstep(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr = pCtrl->mpCharacter_target;
    sceVu0FMATRIX m;
    sceVu0FVECTOR spd = { 0.0f, 0.0f, -6.0f, 0.0f };
    short dir;

    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_set(1296, 0);
        motion_adj_neck_dir(pEm, 10);
        pEm->m750 = 0;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pChr != 0) {
            dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]);
            Vu0_make_matrix_Y(m, dir);
            sceVu0ApplyMatrix(spd, m, spd);
            sceVu0AddVector(pEm->mPos, pEm->mPos, spd);
        }
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
}

#endif
