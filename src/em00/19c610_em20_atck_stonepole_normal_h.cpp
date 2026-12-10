// Recovered from em00.cpp: em20_atck_stonepole_normal_h at 0x19c610, 508 bytes.

#ifndef RECOVERED_EM20_ATCK_STONEPOLE_NORMAL_H_CPP
#define RECOVERED_EM20_ATCK_STONEPOLE_NORMAL_H_CPP

// Recovered from em00.cpp: em20_atck_stonepole_normal_h at 0x19c610, 508 bytes.
// Enemy 20 stone pole attack. Without a weapon it falls back to a plain motion
// and ends the action. Step 0 starts the attack motion and registers the
// attack; step 1 speeds the motion up from frame 27; step 2 slows it at frame
// 33 and raises sand smoke 100 units in front of the weapon; step 3 waits for
// the motion to end, then restores the weapon motion and ends the action.
// Every frame updates the attack parameters and homes in on the target.

#include "include/vu0.h"

class classWEAPON;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned int frame_no_get(unsigned int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x2fc];
    classWEAPON *mpWeapon;          // +0x51c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x6a];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Set_halbert_sandsmoke(classWEAPON *, float *, unsigned short, unsigned int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em20_atck_stonepole_normal_h(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 1);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2612, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 120);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) > 26) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(64, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 32) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(256, 0);
            pCtrl->mTask_rno1++;
            {
                sceVu0FVECTOR pos = { 0.0f, 0.0f, 100.0f, 1.0f };
                Set_halbert_sandsmoke(pEm->mpWeapon, pos, 11, 0x1d4e6c7a);
            }
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    com_attack_param_set(pEm);
    em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
}

#endif
