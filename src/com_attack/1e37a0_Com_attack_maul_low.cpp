// Recovered from com_attack.cpp: Com_attack_maul_low at 0x1e37a0, 320 bytes.
// switch ascending; 0x80000000UL; frame > 38

// Recovered from com_attack.cpp: Com_attack_maul_low at 0x1e37a0, 320 bytes.
// Low maul swing: state 0 sets condition bit 31, initialises the attack and
// plays motion 2612/64; state 1 waits for frame 39 to raise the sand smoke;
// state 2 returns 1 when the motion ends.  The local offset comes from .data
// (build with --data 0x438160).

#ifndef RECOVERED_COM_ATTACK_MAUL_LOW_CPP
#define RECOVERED_COM_ATTACK_MAUL_LOW_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWEAPON;

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[500];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[764];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[260];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[39];
    signed char mCom_attack_combo_count; // +0x64c
};

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Com_attack_tame_ck(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Set_halbert_sandsmoke(classWEAPON *, float *, unsigned short, unsigned int);
extern "C" void com_attack_param_set(classCHARACTER *);

int Com_attack_maul_low(classCHARACTER *pCom)
{
    sceVu0FVECTOR pos0 = { 0.0f, 0.0f, 140.0f, 1.0f };

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 1, 2);
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_add_set(2612, 64);
        pCom->mCom_attack_combo_count = -1;
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        Com_attack_tame_ck(pCom, 11, 1);
        if (frame_no_get(pCom->mpMotion_spline, 0) > 38) {
            Set_halbert_sandsmoke(pCom->mpWeapon, pos0, 11, 0x1d4e6c7a);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif
