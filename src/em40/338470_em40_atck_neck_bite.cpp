// Recovered from em40.cpp: em40_atck_neck_bite at 0x338470, 1972 bytes.
// group 1: em40 jumping neck bite

// Recovered from em40.cpp: em40_atck_neck_bite at 0x338470, 1972 bytes.
// Jumping neck bite. State 0 starts motion 1330 and the bite sound;
// state 1 homes on the target and, when the wind-up ends, launches em40 on
// a trajectory to a point 400 ahead. State 2 runs the jump: while the bite
// is live it checks the line from the player to the head and, on a clean
// hit, grabs the player (state 10). Otherwise the jump falls under gravity
// and on landing em40 either turns into a follow-up (motion 21 or 22 when
// the target is in front) or plays the landing motion (state 3). States
// 10-13 hold the player and pick the release, 20-40 wait for the closing
// motion and end the action.

#ifndef RECOVERED_EM40_ATCK_NECK_BITE_CPP
#define RECOVERED_EM40_ATCK_NECK_BITE_CPP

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

extern classPLAYER *DAT_004e6e60;
extern EM_RES **DAT_00432c40[];
extern int DAT_004ec270;

extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void thread_mask(void *, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void em_com_attack_horming(void *, classCHARACTER *, int);
extern "C" void em40_calc_trajectory(float *, float *, float *, int, float, float, float);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Obstruct_check(void *, float *, float *, unsigned int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void *, unsigned int, int);
extern "C" void Pos_set(void *, float, float, float);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int Obstruct_floor_check(void *, float *, float *);
unsigned int em40_atck_neck_bite_pl_ctrl(classCHARACTER *pCom);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void em40_atck_neck_bite(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classPLAYER *pPl;
    EM40_FREE *pFree;
    classCHARACTER *pChr;
    sceVu0FVECTOR tpos;
    float y0;
    HIT_WORK *pHit_wk;
    int neck_no;
    sceVu0FVECTOR hpos;
    sceVu0FVECTOR ppos;

    pPl = DAT_004e6e60;
    pChr = pCtrl->mpTarget;
    pEm->mHead_move_mask_flag = 1;
    pFree = &pEm->mFree;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000UL;
        func_1b9b10(pEm, 0, 2);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(1330, 64);
        motion_adj_neck_dir(pEm, 10);
        pEm->mNeck_adj_flag = 0;
        pEm->mAttack_hit_flag &= 0xcf;
        thread_mask(pCtrl, 0);
        pFree->mHold = 0;
        pCtrl->mTask_rno1++;
        se_call_setid_com(0x13400909, pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
    case 1:
        em_com_attack_horming(pEm, pChr, 32);
        if (!pEm->mpMotion->v1(0)) {
            break;
        }
        tpos[2] = 400.0f;
        tpos[3] = 1.0f;
        tpos[1] = 0.0f;
        tpos[0] = 0.0f;
        sceVu0ApplyMatrix(tpos, (float (*)[4])pEm->mMatrix, tpos);
        em40_calc_trajectory(pEm->mSpd, pEm->mPos, tpos, 25, 1.0f, 100.0f, 600.0f);
        pEm->mpMotion->frame_add_set(270, 0);
        pEm->mJump_flag = 1;
        pCtrl->mTask_rno1++;
    case 2:
        if ((seq_get(pEm->mpMotion, 0) & 0x40000000) && !(pPl->mCondition & 0x20000000000000UL)) {
            neck_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id]->mNeck_no;
            if (!Obstruct_check(pEm, pPl->mpJoint[0][3], pEm->mpJoint[neck_no][3], 1)) {
                func_1b9920(pEm);
            }
            sceVu0CopyVector(hpos, pEm->mpJoint[neck_no][3]);
            sceVu0CopyVector(ppos, pPl->mpJoint[neck_no][3]);
            if ((unsigned char)pEm->mAttack_hit_flag & 0x30) {
                pHit_wk = pEm->mHit.get_hit_work_adr(pEm->mCom_attack_work_no);
                if (pHit_wk && pHit_wk->mHit_num &&
                    !Obstruct_check(pEm, pPl->mpJoint[0][3], pEm->mpJoint[neck_no][3], 1) &&
                    aux_control_start(pPl, pEm, (void *)em40_atck_neck_bite_pl_ctrl, 0, -1) >= 0) {
                    pPl->mpHolder = pEm;
                    pFree->mHold = 1;
                    pFree->mBite = 0;
                    pFree->mMask = 255;
                    pCtrl->mTask_rno1 = 10;
                    break;
                }
            }
        }
        pEm->mSpd[1] -= 1.0f;
        Pos_set(pEm, 0.0f, pEm->mSpd[1], pEm->mSpd[2]);
        if (pEm->mpMotion->v1(0)) {
            func_23e230(pEm->mpMotion, 0, 0);
        }
        if (pFree->mHold) {
            pFree->mMask = 16;
        }
        if (pEm->mJump_flag == 0) {
            pCtrl->mTask_rno1++;
            if (pChr && pCtrl->mpParam->mRadius_type == 0 &&
                Dir_ck(pEm->mB2, Dir_get(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]), 1024)) {
                pEm->mpMotion->frame_add_set(((RAND_STEP() & 1) ? 21 : 22) | 0x30100, 64);
                pEm->mNeck_adj_flag = 1;
            } else {
                pEm->mpMotion->frame_add_set(0x70144, 64);
            }
        } else {
            pEm->mpMotion->mFlag |= 8;
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0)) {
            switch (motion_no_get(pEm->mpMotion, 0)) {
            case 22:
            case 21:
                pEm->mNeck_adj_flag = 2;
                break;
            }
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 10:
        pEm->mpMotion->frame_add_set(2618, 64);
        pEm->mJump_flag = 0;
        if (Obstruct_floor_check(pEm, &y0, tpos)) {
            pEm->mPos[1] = y0;
        }
        pCtrl->mTask_rno1++;
    case 11:
        pFree->mMask = 255;
        if (pEm->mpMotion->v1(0)) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 12:
        pEm->mpMotion->frame_add_set(2629, 64);
        pCtrl->mTask_rno1++;
    case 13:
        pFree->mMask = 255;
        switch (pFree->mBite) {
        case 16:
            pEm->mpMotion->frame_add_set(2623, 64);
            pCtrl->mTask_rno1 = 30;
            break;
        case 17:
            pEm->mpMotion->frame_add_set(2624, 64);
            pFree->mBite = 32;
            pCtrl->mTask_rno1 = 40;
            break;
        }
        if (!(pPl->mCondition2 & 0x80)) {
            pEm->mpMotion->frame_add_set(0x130a3f, 64);
            pCtrl->mTask_rno1 = 40;
        }
        break;
    case 20:
        pFree->mMask = 255;
        if (pEm->mpMotion->v1(0)) {
            func_23e230(pEm->mpMotion, 0, 0);
        }
        break;
    case 30:
    case 40:
        pFree->mMask = 255;
        if (pEm->mpMotion->v1(0)) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 41:
        break;
    }
}

#endif
