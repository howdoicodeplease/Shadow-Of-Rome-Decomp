// Recovered from pl10.cpp: pl10_move_roll_taru at 0x282ad0, 812 bytes.
// group2 clean C: rigid body pointer loaded into a local before the ScaleVector call

// pl10_move_roll_taru at 0x282ad0, 812 bytes.
// Player 10 rolling a barrel: turns to it, plays the push motion, then
// sets the barrel rolling away from the hand.

#ifndef RECOVERED_PL10_MOVE_ROLL_TARU_CPP
#define RECOVERED_PL10_MOVE_ROLL_TARU_CPP

#include "include/vu0.h"

class classRIGIDBODY {
public:
    void reflection_wall(float *pos, float *spd, float a, float b, float c);
};

class classPHYSICS {
public:
    unsigned char _pad_0[0x10];
    classRIGIDBODY *mpRigid;               // +0x10
    void physics_jnt_enable(unsigned int jnt_no, float *speed, float rot_random_power);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    unsigned int frame_no_get(unsigned int no);
};

struct PL_JNT_INFO {
    unsigned char _pad_0[8];
    unsigned char mJnt;                    // +0x8
};

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char m8;                      // +0x8
    unsigned char m9;                      // +0x9
    unsigned char _pad_a[0x16 - 0xa];
    unsigned char mRno0;                   // +0x16
    unsigned char mRno1;                   // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                          // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX *mpJnt_mat;              // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x234 - 0x220];
    classPHYSICS *mpPhysics;               // +0x234
    unsigned char _pad_238[0x514 - 0x238];
    classCHARACTER *mpTarget;              // +0x514

    void com_wep_ex_motion_set(int no, int mode);
};

class classPLAYER : public classCHARACTER {
};

extern PL_JNT_INFO **DAT_00432c40[];

int Dir_move(short *, short, short);
short Dir_get(float, float, float, float);
void Vu0_make_matrix_XY(sceVu0FMATRIX, short, short);
float Fpu_normalize(float *, float *);
void Pl_wait_param_set(classPLAYER *, int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

unsigned int pl10_move_roll_taru(classPLAYER *pPl)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR spd;
    unsigned int motion0;
    unsigned int ret_flag;
    sceVu0FMATRIX mat;
    classRIGIDBODY *pRigid;

    ret_flag = 0;
    switch (pPl->mRno0) {
    case 0:
        pPl->mpMotion_spline->set(2561, 0);
        pPl->mRno0++;
    case 1:
        if (!Dir_move(&pPl->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pPl->mpTarget->mPos[0], pPl->mpTarget->mPos[2]), 128)) {
            pPl->mRno0++;
        }
        break;
    case 2:
        pPl->com_wep_ex_motion_set(4, 227);
        switch (pPl->mRno1) {
        case 0:
            motion0 = 76;
            pPl->mRno0++;
            break;
        case 1:
            motion0 = 77;
            pPl->mRno0++;
            break;
        case 2:
            motion0 = 78;
            pPl->mRno0 += 2;
            break;
        }
        pPl->mpMotion_spline->set(motion0 | 0xa00, 0x40040);
        break;
    case 3:
        if (pPl->mpMotion_spline->frame_no_get(0) > 22) {
            pPl->mpTarget->mRot_y = pPl->mRot_y;
            spd[0] = 0.0f;
            spd[1] = 3.0f;
            spd[2] = 0.0f;
            spd[3] = 0.0f;
            pPl->mpTarget->mpPhysics->physics_jnt_enable(0, spd, 0.0f);
            pPl->mRno0++;
            se_call(0x18080600, (unsigned int)pPl->mpTarget, pPl->mpTarget->mPos, 0, 0, 0);
        }
        break;
    case 4:
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = 1.0f;
        spd[3] = 0.0f;
        Vu0_make_matrix_XY(mat, 3584, pPl->mpTarget->mRot_y);
        sceVu0ApplyMatrix(spd, mat, spd);
        Fpu_normalize(spd, spd);
        pRigid = pPl->mpTarget->mpPhysics->mpRigid;
        sceVu0ScaleVector(pos, pPl->mpJnt_mat[DAT_00432c40[pPl->m8][pPl->m9]->mJnt][3], 0.01f);
        pRigid->reflection_wall(pos, spd, 0.2f, 1.0f, 0.7f);
        pPl->mRno0++;
        break;
    case 5:
        if (pPl->mpMotion_spline->end_check(0)) {
            Pl_wait_param_set(pPl, 0);
            ret_flag = 1;
        }
        break;
    }
    if (pPl->mRno0 < 5) {
        pPl->mCondition |= 1;
    } else {
        pPl->mCondition |= 2;
    }
    return ret_flag;
}

#endif
