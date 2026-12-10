// Recovered from em02.cpp: em02_action_plead_life at 0x25a950, 1152 bytes.
// em02 plead for life

// Recovered from em02.cpp: em02_action_plead_life at 0x25a950, 1152 bytes.
// em02 begs for its life. State 0 kneels with the motion for its weapon
// type (type 3 picks it from the weapons it holds), takes the plead time
// from the action data and, for the first type of soldier 2 or 18,
// sometimes wets itself. State 1 starts the plead loop and the begging
// voice; state 2 waits out the timer and then gets up or ends; state 3
// waits for the get-up motion. Every frame it faces its target, fixes its
// hands for the kneel motions and marks itself as pleading.

#ifndef RECOVERED_EM02_ACTION_PLEAD_LIFE_CPP
#define RECOVERED_EM02_ACTION_PLEAD_LIFE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

struct EM_ACTION_DATA {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
    unsigned char _pad_3a[2];
    int mTime;                      // +0x3c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x51c - 0x272];
    void *mpWeapon[2];              // +0x51c
    unsigned char _pad_524[0x6fb - 0x524];
    signed char mHand_chg_cancel_flag; // +0x6fb
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69c - 0x633];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EM_ACTION_DATA *mpAction;       // +0xb54
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int Set_body_urine(classOBJ_MODEL *, float, unsigned int);
extern "C" unsigned int Set_ground_oil(classOBJ_MODEL *, float *, unsigned short, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char,
                                  float *, unsigned int, signed char, unsigned char);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void special_hand_parts_set(classEMNPC_EX *, int);

void em02_action_plead_life(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    int type;
    int mot;

    pObj = pCtrl->mpCharacter_target;
    type = pCtrl->mpAction->mType;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        pCtrl->mTask_rno2 = type;
        switch (type) {
        case 0:
            mot = 229;
            break;
        case 1:
            mot = 231;
            break;
        case 2:
            mot = 233;
            break;
        case 3:
            if (pEm->mpWeapon[0] && pEm->mpWeapon[1]) {
                pCtrl->mTask_rno2 = 0;
                mot = 229;
            } else if (pEm->mpWeapon[1]) {
                mot = 233;
                pCtrl->mTask_rno2 = 2;
            } else if (pEm->mpWeapon[0]) {
                mot = 231;
                pCtrl->mTask_rno2 = 1;
            } else {
                pCtrl->mTask_rno2 = 0;
                mot = 229;
            }
            break;
        }
        pEm->mpMotion->frame_add_set(mot | 0xa00, 64);
        pEm->mTimer0 = pCtrl->mpAction->mTime;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno2 = 0;
        switch (pEm->mId) {
        case 2:
        case 18:
            if (type == 0) {
                if (!(RAND_STEP() & 2)) {
                    sceVu0FVECTOR norm = { 0.0f, 1.0f, 0.0f, 1.0f };

                    Set_body_urine((classOBJ_MODEL *)pEm, 10.0f, 300);
                    Set_ground_oil((classOBJ_MODEL *)pEm, norm, 480, 5);
                    pCtrl->mTask_rno2 = 1;
                }
            }
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_ex_motion_set(pEm, 0, 0);
            switch (pCtrl->mTask_rno2) {
            case 0:
                mot = 230;
                break;
            case 1:
                mot = 232;
                break;
            case 2:
                mot = 234;
                break;
            }
            pEm->mpMotion->frame_add_set(mot | 0xa00, 64);
            pCtrl->mTask_rno1++;
            se_call_setid_com(0x23020909, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0,
                              0);
        }
        break;
    case 2:
        if (pEm->mTimer0 >= 0) {
            if (--pEm->mTimer0 <= 0) {
                if (pCtrl->mTask_rno2 == 0) {
                    pEm->mpMotion->frame_add_set(0x430f7a, 64);
                    pCtrl->mTask_rno1++;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
            }
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        pCtrl->mTask_rno1++;
        func_253ba0(pEm, pCtrl);
        break;
    }
    em_com_attack_horming(pEm, pObj, 64);
    // Motions 229..234 are the kneel and plead motions. The switch is written
    // on (motion - 229): a switch on the motion itself makes MWCC normalise
    // the jump-table index with addi, while retail has addiu.
    switch (motion_no_get(pEm->mpMotion, 0) - 229) {
    case 0:
    case 1:
        pEm->mHand_chg_cancel_flag = 1;
        special_hand_parts_set(pEm, 0);
        special_hand_parts_set(pEm, 1);
        break;
    case 2:
    case 3:
        pEm->mHand_chg_cancel_flag = 1;
        special_hand_parts_set(pEm, 0);
        break;
    case 4:
    case 5:
        pEm->mHand_chg_cancel_flag = 1;
        special_hand_parts_set(pEm, 1);
        break;
    }
    pEm->mCondition |= (0x10000000UL << 32) | 1;
    if (pCtrl->mTask_rno2) {
        pEm->mCondition |= 0x4000000000000000UL;
    }
}

#endif
