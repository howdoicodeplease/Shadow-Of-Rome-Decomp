// Recovered from em40.cpp: em40_action_jump00 at 0x339c60, 284 bytes.
// from autodraft; neck-bite layouts

// Recovered from em40.cpp: em40_action_jump00 at 0x339c60, 284 bytes.
// em40 jump: picks the jump motion by where the target is (9 to one side,
// 10 to the other, 11 straight), turns the neck to follow and advances the
// controller task.

#ifndef RECOVERED_EM40_ACTION_JUMP00_CPP
#define RECOVERED_EM40_ACTION_JUMP00_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

struct HIT_WORK {
    unsigned char _pad_0[0xa0];
    int mHit_num;                   // +0xa0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

struct EM40_FREE {
    unsigned char m0;
    unsigned char mMask;            // +0x1
    signed char mBite;              // +0x2
    signed char mHold;              // +0x3
};

struct EM_RES {
    unsigned char _pad_0[10];
    unsigned char mNeck_no;         // +0xa
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mRadius_type;     // +0x39
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0xe0 - 0x38];
    sceVu0FMATRIX *mpJoint;         // +0xe0
    unsigned char _pad_e4[0x484 - 0xe4];
    void *mpHolder;                 // +0x484
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[5];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[22];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x60 - 0x28];
    float mMatrix[3][4];            // +0x60 (rotation rows of the world matrix)
    sceVu0FVECTOR mPos;             // +0x90 (its translation row)
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX *mpJoint;         // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x430 - 0x250];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x4c8 - 0x431];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x63d - 0x4c9];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned char _pad_63e[0x71d - 0x63e];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x750 - 0x71e];
    short mNeck_adj_flag;           // +0x750
    unsigned char _pad_752[0x775 - 0x752];
    signed char mHead_move_mask_flag; // +0x775
    unsigned char _pad_776[0x9a0 - 0x776];
    EM40_FREE mFree;                // +0x9a0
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

extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void thread_mask(void *, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);

void em40_action_jump00(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pTarget = pCtrl->mpTarget;
    unsigned int mot;
    short dir;

    pEm->mCondition |= 0x80000000;
    com_wep_ex_motion_set(pEm, 0, 0);
    mot = 11;
    if (pTarget != 0 && pCtrl->mpParam->mRadius_type != 0) {
        dir = Dir_ck(pEm->mB2, Dir_get(pEm->mPos[0], pEm->mPos[2], pTarget->mPos[0], pTarget->mPos[2]), 64);
        if (dir > 0) {
            mot = 9;
        } else if (dir < 0) {
            mot = 10;
        }
    }
    pEm->mpMotion->frame_add_set(mot | 0x500, 64);
    motion_adj_neck_dir(pEm, 10);
    pEm->mNeck_adj_flag = 1;
    pEm->mAttack_hit_flag &= 0xcf;
    thread_mask(pCtrl, 0);
    pCtrl->mTask_rno1++;
}

#endif
