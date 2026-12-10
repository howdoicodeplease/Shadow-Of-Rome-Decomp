// Recovered from em00.cpp: em20_atck_stonepole_normal_v at 0x19c810, 984 bytes.

#ifndef RECOVERED_EM20_ATCK_STONEPOLE_NORMAL_V_CPP
#define RECOVERED_EM20_ATCK_STONEPOLE_NORMAL_V_CPP

// Recovered from em00.cpp: em20_atck_stonepole_normal_v at 0x19c810, 984 bytes.
// Enemy 20 vertical stone pole swing. Without a weapon it falls back to a
// plain motion and ends the action. Step 0 starts the attack motion and
// registers the attack; step 1 speeds the motion up after frame 64; step 2
// slows it after frame 70; step 3 waits for the motion to end and plays the
// hit sound at frame 112 when the swing connected. Once past frame 54 the
// maul effect goes off at the weapon tip; when the swing hit nothing the
// pole takes a third of its durability in damage and, if that breaks it,
// the break motion plays and step 4 waits for it to end.

#include "include/vu0.h"

class classOBJ_MODEL;

struct WEP_PARAM {
    short mLife;                    // +0x0
    unsigned char _pad_2[0x26];
};

extern WEP_PARAM DAT_00451fc0[];

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0xdd];
    float (*mpMtx)[4];              // +0xe0
    unsigned char _pad_e4[0x29e];
    short mLife;                    // +0x382

    int life_set(int type, int val);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned int frame_no_get(unsigned int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x2fc];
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
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em20_atck_stonepole_normal_v(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classWEAPON *pWep = pEm->mpWeapon;

    if (pCtrl->mTask_rno1 < 4 && pWep == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 0);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2611, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 120);
        thread_mask(pCtrl, 0);
        pEm->mAttack_hit_flag &= 0xcf;
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = 0;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) > 64) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(64, 0);
            pCtrl->mTask_rno1++;
        }
        com_attack_param_set(pEm);
        em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 70) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(256, 0);
            pCtrl->mTask_rno1++;
        }
        com_attack_param_set(pEm);
        em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        com_attack_param_set(pEm);
        em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
        if (pEm->mpMotion->frame_no_get(0) == 112 && (pEm->mAttack_hit_flag & 0x30)) {
            se_call_setid_com(0x2200090a, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        }
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    if (pCtrl->mTask_rno2 == 0 && pEm->mpMotion->frame_no_get(0) > 54) {
        sceVu0FVECTOR pos = { 0.0f, 0.0f, 100.0f, 1.0f };

        sceVu0ApplyMatrix(pos, pWep->mpMtx, pos);
        pos[1] = pos[1] - 5.0f;
        Set_maul_efc(pos);
        if (!(pEm->mAttack_hit_flag & 0xf0) && pWep != 0) {
            pWep->life_set(0, -DAT_00451fc0[pWep->mId].mLife / 3);
            if (pWep->mLife <= 0) {
                pEm->mpMotion->frame_add_set(2692, 64);
                pCtrl->mTask_rno1 = 4;
            }
        }
        pCtrl->mTask_rno2++;
    }
}

#endif
