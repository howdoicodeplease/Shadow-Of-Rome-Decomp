// Recovered from em00.cpp: em20_atck_hammer_normal_fake at 0x19ce90, 900 bytes.

#ifndef RECOVERED_EM20_ATCK_HAMMER_NORMAL_FAKE_CPP
#define RECOVERED_EM20_ATCK_HAMMER_NORMAL_FAKE_CPP

// Recovered from em00.cpp: em20_atck_hammer_normal_fake at 0x19ce90, 900 bytes.
// Enemy 20 feint with the hammer. Without a weapon it falls back to a plain
// motion and ends the action. Step 0 starts the swing motion and registers
// the attack, then jumps straight to step 4. Step 4 waits for frame 100 and,
// for attack types 0 (only when the first swing hit) and 2, re-arms a second
// attack. Step 5 waits for the motion to end and ends the action. Every frame
// updates the attack parameters, homes in on the target, and raises sand
// smoke once when the hammer lands in motions 0x33 and 0x38. Steps 2 and 3
// are an unused slow-down path.

#include "include/vu0.h"

class classWEAPON;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned int frame_no_get(unsigned int no);
    unsigned char motion_no_get(unsigned int no);
};

struct EM_ATCK_DATA {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x2aa];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x1fd];
    unsigned char mAttack_hit_flag; // +0x71d
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x4b4];
    EM_ATCK_DATA *mpAtck;           // +0xb54
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" int atck_disable_time_add(void *, classEMNPC_EX *, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Set_halbert_sandsmoke(classWEAPON *, float *, unsigned short, unsigned int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em20_atck_hammer_normal_fake(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL * pObj;
    int type = pCtrl->mpAtck->mType;
    sceVu0FVECTOR pos0 = { 0.0f, 0.0f, 140.0f, 1.0f };

    pObj = pCtrl->mpCharacter_target;
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 10);
        pEm->mpMotion->frame_add_set(2611, 64);
        pEm->mAttack_hit_flag &= 0xcf;
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        pCtrl->mTask_rno1 = 4;
        pCtrl->mTask_rno2 = 0;
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 20) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            pEm->mTimer0 = 15;
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (--pEm->mTimer0 == 0) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(256, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        if (pEm->mpMotion->frame_no_get(0) > 100) {
            if ((type == 0 && (pEm->mAttack_hit_flag & 0xf0)) || type == 2) {
                pEm->mAttack_hit_flag &= 0xcf;
                com_attack_param_init(pEm, 1, 12);
                atck_disable_time_add(&DAT_004e7ce0, pEm, 60);
                pEm->mpMotion->frame_add_set(2616, 64);
            }
            pCtrl->mTask_rno1++;
            pCtrl->mTask_rno2 = 0;
        }
        break;
    case 5:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    com_attack_param_set(pEm);
    if (pObj) {
        em_com_attack_horming(pEm, pObj, 64);
    }
    switch (pEm->mpMotion->motion_no_get(0)) {
    case 0x33:
        if (pCtrl->mTask_rno2 == 0 && pEm->mpMotion->frame_no_get(0) > 60) {
            Set_halbert_sandsmoke(pEm->mpWeapon, pos0, 11, 0x3b4e6c7a);
            pCtrl->mTask_rno2++;
        }
        break;
    case 0x38:
        if (pCtrl->mTask_rno2 == 0 && pEm->mpMotion->frame_no_get(0) > 29) {
            Set_halbert_sandsmoke(pEm->mpWeapon, pos0, 11, 0x3b4e6c7a);
            pCtrl->mTask_rno2++;
        }
        break;
    }
}

#endif
