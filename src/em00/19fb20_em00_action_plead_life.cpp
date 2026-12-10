// Recovered from em00.cpp: em00_action_plead_life at 0x19fb20, 948 bytes.

// Recovered from em00.cpp: em00_action_plead_life at 0x19fb20, 948 bytes.
// The enemy begs for its life: kneel motion (type from the action
// parameter), sometimes (ids 0 and 16, type 0, random) wets itself, then the
// plead loop, a timer, the get-up motion and the end of the action. Keeps
// homing on the target and sets the hand-parts state for motions 229-232.

#ifndef RECOVERED_EM00_ACTION_PLEAD_LIFE_CPP
#define RECOVERED_EM00_ACTION_PLEAD_LIFE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(unsigned int no);
    virtual void set(unsigned int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x20 - 0x3];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x6fb - 0x272];
    signed char mHand_chg_cancel_flag; // +0x6fb
};

struct EM_ACT_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
    unsigned char _pad_3a[2];
    int mTime;                      // +0x3c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69c - 0x633];
    classOBJ_MODEL * mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EM_ACT_PARAM * mpParam;         // +0xb54
};

extern unsigned int DAT_004ec270;
#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" unsigned int Set_body_urine(classEMNPC_EX *, float, unsigned int);
extern "C" unsigned int Set_ground_oil(classEMNPC_EX *, float *, unsigned short, unsigned char);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void special_hand_parts_set(classEMNPC_EX *, int);

void em00_action_plead_life(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL * pObj = pCtrl->mpCharacter_target;
    int type = pCtrl->mpParam->mType;

    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion_spline->set(0xa00 | (type ? 0xe7 : 0xe5), 64);
        pEm->mTimer0 = pCtrl->mpParam->mTime;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno2 = 0;
        switch (pEm->mId) {
        case 0:
        case 16:
            if (type == 0) {
                if (!(RAND() & 2)) {
                    sceVu0FVECTOR norm = { 0.0f, 1.0f, 0.0f, 1.0f };
                    Set_body_urine(pEm, 10.0f, 300);
                    Set_ground_oil(pEm, norm, 720, 5);
                    pCtrl->mTask_rno2 = 1;
                }
            }
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion_spline->end_check(0)) {
            com_wep_ex_motion_set(pEm, 0, 0);
            if (type == 0) {
                pEm->mpMotion_spline->set(0xae6, 64);
            } else {
                pEm->mpMotion_spline->set(0xe8, 64);
            }
            pCtrl->mTask_rno1++;
            se_call_setid_com(0x23000909, pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        }
        break;
    case 2:
        if (pEm->mTimer0 >= 0) {
            if (--pEm->mTimer0 <= 0) {
                if (type == 0) {
                    pEm->mpMotion_spline->set(0x430f7a, 64);
                    frame_add_set(pEm->mpMotion_spline, 128, 0);
                    pCtrl->mTask_rno1++;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
            }
        }
        break;
    case 3:
        if (pEm->mpMotion_spline->end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        pCtrl->mTask_rno1++;
        Human_action_end(pEm, pCtrl);
        break;
    }
    em_com_attack_horming(pEm, pObj, 64);
    switch (motion_no_get(pEm->mpMotion_spline, 0)) {
    case 229:
    case 230:
        pEm->mHand_chg_cancel_flag = 1;
        special_hand_parts_set(pEm, 0);
        special_hand_parts_set(pEm, 1);
        break;
    case 231:
    case 232:
        pEm->mHand_chg_cancel_flag = 1;
        special_hand_parts_set(pEm, 0);
        break;
    }
    pEm->mCondition |= 0x1000000000000001UL;
    if (pCtrl->mTask_rno2 != 0) {
        pEm->mCondition |= 0x4000000000000000UL;
    }
}

#endif
