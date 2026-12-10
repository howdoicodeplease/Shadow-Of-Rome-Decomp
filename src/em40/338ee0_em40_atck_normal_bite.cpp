// Recovered from em40.cpp: em40_atck_normal_bite at 0x338ee0, 936 bytes.
// em40 normal bite

// Recovered from em40.cpp: em40_atck_normal_bite at 0x338ee0, 936 bytes.
// Normal bite. State 0 starts motion 2613 with the neck turned and the
// attack blocked for others. State 1 runs until frame 25: while the bite
// is live and the player is not already held, it checks the line from the
// player to the head, and on a clean hit it grabs the player (motion 2625,
// state 10). State 10 plays the hold or release motion, and state 20 ends
// the action when the motion finishes.

#ifndef RECOVERED_EM40_ATCK_NORMAL_BITE_CPP
#define RECOVERED_EM40_ATCK_NORMAL_BITE_CPP

#include "include/vu0.h"

class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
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
};

struct EM_RES {
    unsigned char _pad_0[10];
    unsigned char mNeck_no;         // +0xa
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
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[22];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    sceVu0FMATRIX *mpJoint;         // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x430 - 0x220];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x63d - 0x431];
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
};

extern char DAT_004e7ce0 __attribute__((section(".data")));
extern classPLAYER *DAT_004e6e60;
extern EM_RES **DAT_00432c40[];

extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Obstruct_check(void *, float *, float *, unsigned int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void *, unsigned int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
unsigned int em40_atck_normal_bite_pl_ctrl(classCHARACTER *pCom);

void em40_atck_normal_bite(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classPLAYER *pPl;
    EM40_FREE *pFree;
    HIT_WORK *pHit_wk;
    int neck_no;
    sceVu0FVECTOR hpos;

    pPl = DAT_004e6e60;
    pFree = &pEm->mFree;
    pFree->mMask = 16;
    pEm->mHead_move_mask_flag = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000UL;
        func_1b9b10(pEm, 0, 3);
        pFree->mBite = 0;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2613, 64);
        motion_adj_neck_dir(pEm, 10);
        pEm->mNeck_adj_flag = 0;
        func_1d3e20(&DAT_004e7ce0, pEm, 1, 120);
        pEm->mAttack_hit_flag &= 0xcf;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) < 25) {
            if (!(seq_get(pEm->mpMotion, 0) & 0x80000000)) {
                break;
            }
            if (pPl->mCondition & 0x20000000000000UL) {
                break;
            }
            neck_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id]->mNeck_no;
            if (!Obstruct_check(pEm, pPl->mpJoint[0][3], pEm->mpJoint[neck_no][3], 1)) {
                func_1b9920(pEm);
            }
            sceVu0CopyVector(hpos, pEm->mpJoint[neck_no][3]);
            if (!(pEm->mAttack_hit_flag & 0x30)) {
                break;
            }
            pHit_wk = pEm->mHit.get_hit_work_adr(pEm->mCom_attack_work_no);
            if (!pHit_wk || !pHit_wk->mHit_num) {
                break;
            }
            if (Obstruct_check(pEm, pPl->mpJoint[0][3], pEm->mpJoint[neck_no][3], 1)) {
                break;
            }
            if (aux_control_start(pPl, pEm, (void *)em40_atck_normal_bite_pl_ctrl, 0, -1) < 0) {
                break;
            }
            pPl->mpHolder = pEm;
            pEm->mpMotion->frame_add_set(2625, 64);
            pCtrl->mTask_rno1 = 10;
            pFree->mBite = 1;
        } else {
            pCtrl->mTask_rno1 = 20;
        }
        break;
    case 10:
        switch (pFree->mBite) {
        case 16:
            pEm->mpMotion->frame_add_set(2626, 64);
            pCtrl->mTask_rno1 = 20;
            break;
        case 17:
            pEm->mpMotion->frame_add_set(2614, 64);
            pFree->mBite = 32;
            pCtrl->mTask_rno1 = 20;
            break;
        }
        if (!(pPl->mCondition2 & 0x80)) {
            pEm->mpMotion->frame_add_set(2626, 64);
            pCtrl->mTask_rno1 = 20;
        }
        break;
    case 20:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
