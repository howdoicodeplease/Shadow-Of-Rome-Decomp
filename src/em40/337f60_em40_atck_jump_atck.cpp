// Recovered from em40.cpp: em40_atck_jump_atck at 0x337f60, 452 bytes.
// em40 jump attack driver; no helpers

// em40_atck_jump_atck  0x337f60  (452 bytes)
// Em40 jump attack: starts the jump-attack motion with its sound, runs the
// take-off and landing phases, then ends the action when the landing motion
// finishes.

#ifndef RECOVERED_EM40_ATCK_JUMP_ATCK_CPP
#define RECOVERED_EM40_ATCK_JUMP_ATCK_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    int motion_no_get(unsigned int no);
    void frame_add_set(int frame, unsigned int attr);
};

class classEM_CTRLCODE {
public:
    void thread_mask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x71d - 0x220];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x750 - 0x71e];
    short mNeck_adj_flag;           // +0x750
    unsigned char _pad_752[0x775 - 0x752];
    signed char mHead_move_mask_flag; // +0x775

    void com_attack_param_init(int, int);
    void com_attack_param_set();
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void em40_action_jump10(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl, int flag);
void em40_action_jump21(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *,
                       unsigned int, signed char, unsigned char);

void em40_atck_jump_atck(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mHead_move_mask_flag = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->com_attack_param_init(0, 1);
        pEm->mCondition |= 0x80000000;
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->mot_set(0x532, 64);
        pEm->motion_adj_neck_dir(10);
        pEm->mNeck_adj_flag = 1;
        pEm->mAttack_hit_flag &= 0xcf;
        pCtrl->thread_mask(0);
        pCtrl->mTask_rno1++;
        se_call_setid_com(0x13400909, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        break;
    case 1:
        em40_action_jump10(pEm, pCtrl, 1);
        break;
    case 2:
        em40_action_jump21(pEm, pCtrl);
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            switch ((unsigned char)pEm->mpMotion->motion_no_get(0)) {
            case 22:
            case 21:
                pEm->mNeck_adj_flag = 2;
                break;
            }
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        break;
    }
    pEm->com_attack_param_set();
}

#endif
