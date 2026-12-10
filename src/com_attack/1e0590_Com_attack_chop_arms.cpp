// Recovered from com_attack.cpp: Com_attack_chop_arms at 0x1e0590, 500 bytes.
// clone of issen with seq_get states

// Recovered from com_attack.cpp: Com_attack_chop_arms at 0x1e0590, 500 bytes.
// Chop arms: state 0 sets condition bit 31, initialises the attack and plays
// motion 2741/64; state 1 waits for sequence bit 31 to rise and state 2 for it
// to fall, then re-initialises the attack (1, 9); state 3 returns 1 when the
// motion ends.  Otherwise the
// attack parameters are applied and, unless both fighters have a group, the
// 1-on-1 aux camera frames both fighters 40 units above their positions.

#ifndef RECOVERED_COM_ATTACK_CHOP_ARMS_CPP
#define RECOVERED_COM_ATTACK_CHOP_ARMS_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[756];
    classCHARACTER *mpTarget; // +0x514
    unsigned char _pad_518[268];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[39];
    signed char mCom_attack_combo_count; // +0x64c
};

extern char DAT_00523230[];

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classCHARACTER *);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_chop_arms(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->mpTarget;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 1, 8);
        com_wep_ex_motion_set(pCom, 1, 0);
        pCom->mpMotion_spline->frame_add_set(2741, 64);
        pCom->mCom_attack_combo_count = -1;
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (seq_get(pCom->mpMotion_spline, 0) & 0x80000000)
            pCom->mCom_attack_rno0++;
        break;
    case 2:
        if (!(seq_get(pCom->mpMotion_spline, 0) & 0x80000000)) {
            com_attack_param_init(pCom, 1, 9);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pCom);
    if (pCom->mGroup == 0 || pTgt->mGroup == 0) {
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
        sceVu0CopyVector(pos0, pCom->mPos);
        sceVu0CopyVector(pos1, pTgt->mPos);
        pos0[1] += 40.0f;
        pos1[1] += 40.0f;
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.7f, 1.8f, 100, 1100, 53);
    }
    return 0;
}

#endif
