// Recovered from com_attack.cpp: Com_attack_halbert_normal at 0x1e4230, 352 bytes.
// state 0 falls into 1; bank select via ?:

// Recovered from com_attack.cpp: Com_attack_halbert_normal at 0x1e4230, 352 bytes.
// Normal halbert swing: state 0 sets condition bit 31, initialises the attack
// and plays motion 0xa67 (bank 12 when condition bit 30 of m28 is set), then
// falls into state 1, which raises the sand smoke from frame 28; state 2
// returns 1 when the motion ends.  The local offset comes from .data (build
// with --data 0x438150).

#ifndef RECOVERED_COM_ATTACK_HALBERT_NORMAL_CPP
#define RECOVERED_COM_ATTACK_HALBERT_NORMAL_CPP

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
    unsigned long m28; // +0x28
    unsigned char _pad_30[492];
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

int Com_attack_halbert_normal(classCHARACTER *pCom)
{
    sceVu0FVECTOR pos0 = { 0.0f, 0.0f, 140.0f, 1.0f };

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_wep_ex_motion_set(pCom, 0, 0);
        com_attack_param_init(pCom, 1, 1);
        pCom->mpMotion_spline->frame_add_set((((pCom->m28 & 0x40000000) ? 12 : 0) << 16) | 0xa67, 64);
        pCom->mCom_attack_combo_count = -1;
        pCom->mCom_attack_rno0++;
    case 1:
        Com_attack_tame_ck(pCom, 12, 0);
        if (frame_no_get(pCom->mpMotion_spline, 0) > 27) {
            Set_halbert_sandsmoke(pCom->mpWeapon, pos0, 11, 0x3b4e6c7a);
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
