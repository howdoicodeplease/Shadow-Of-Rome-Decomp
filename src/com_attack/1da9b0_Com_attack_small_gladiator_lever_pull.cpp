// Recovered from com_attack.cpp: Com_attack_small_gladiator_lever_pull at 0x1da9b0, 660 bytes.
// first shape

// Recovered from com_attack.cpp: Com_attack_small_gladiator_lever_pull at
// 0x1da9b0, 660 bytes.
// State 0 sets condition bit 31, turns the character to face the lever and
// holds it at the lever's grip offset (.data 0x438210), then either skips to
// state 2 when motion 186 is already running with its loop flag set, or plays
// motion 2746/64, sets the jump flag and drops both weapons, falling into
// state 1, which moves to state 2 when the motion ends.  State 2 plays the
// pull (0x10000aba) unless it is already running, saves the position and
// falls into state 3, which restores it when the motion ends.

#ifndef RECOVERED_COM_ATTACK_SMALL_GLADIATOR_LEVER_PULL_CPP
#define RECOVERED_COM_ATTACK_SMALL_GLADIATOR_LEVER_PULL_CPP

#include "include/vu0.h"

class classWEAPON;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    unsigned char _pad_4[48];
    unsigned int m34; // +0x34
    unsigned char _pad_38[408];
    unsigned char *m1d0; // +0x1d0
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[144];
    float mPos[4] __attribute__((aligned(16))); // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[612];
    classOBJ_MODEL *m484; // +0x484
    unsigned char _pad_488[64];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[83];
    classWEAPON *mpWeapon; // +0x51c
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[236];
    float m610[4] __attribute__((aligned(16))); // +0x610
    unsigned char _pad_620[2];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_rno1; // +0x625
};

extern float DAT_00438210[];

extern "C" short Dir_get(float, float, float, float);
extern "C" void hold_pos_move_core(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, int, unsigned char);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

int Com_attack_small_gladiator_lever_pull(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        if (pCom->m484 != 0) {
            pCom->mCom_attack_timer = Dir_get(pCom->mPos[0], pCom->mPos[2], pCom->m484->mPos[0], pCom->m484->mPos[2]);
            hold_pos_move_core(pCom, pCom->m484, DAT_00438210, pCom->mCom_attack_timer + 0x800, 1, 1, 255, 1);
            pCom->mb2 = pCom->mCom_attack_timer + 24;
        }
        if (motion_no_get(pCom->mpMotion_spline, 0) == 186 && pCom->mpMotion_spline->m1d0[0x2e8] > 0) {
            pCom->mCom_attack_rno0 = 2;
            break;
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_set(2746, 64);
        pCom->mJump_flag = 2;
        pCom->mpMotion_spline->m34 |= 8;
        pCom->mCom_attack_rno0++;
        if (pCom->mpWeapon != 0)
            throw_param_set(pCom->mpWeapon, 3, 0);
        if (pCom->m520 != 0)
            throw_param_set(pCom->m520, 4, 0);
    case 1:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mCom_attack_rno0 = 2;
        }
        break;
    case 2:
        com_wep_ex_motion_set(pCom, 0, 0);
        if (motion_no_get(pCom->mpMotion_spline, 0) != 186 || pCom->mpMotion_spline->m1d0[0x2e8] != 1) {
            pCom->mpMotion_spline->frame_set(0x10000aba, 64);
            pCom->mpMotion_spline->m34 |= 8;
        }
        sceVu0CopyVector(pCom->m610, pCom->mPos);
        pCom->m610[3] = 1.0f;
        pCom->mCom_attack_rno0++;
        pCom->mCom_attack_rno1 = 0;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0)
            sceVu0CopyVector(pCom->mPos, pCom->m610);
        break;
    }
    pCom->mCondition |= 0x20008000000000UL;
    return 0;
}

#endif
