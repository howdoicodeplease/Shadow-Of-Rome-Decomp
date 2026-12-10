// Recovered from pl_common.cpp: Pl_move_crouch at 0x165740, 448 bytes.
// Pl_move_crouch

#ifndef RECOVERED_PL_MOVE_CROUCH_CPP
#define RECOVERED_PL_MOVE_CROUCH_CPP

// Recovered from player.cpp: Pl_move_crouch at 0x165740, 448 bytes. The
// player crouching. Unless the crouch scroll check is on, the camera keeps
// row 8's matrix (the root joint's) as its crouch point and gets an extra
// camera flag. The first frame starts the weapon's extra crouch motion and
// the crouch motion (a different one while carrying). Each frame, while
// pad bit 0x10000 is held the condition gains bit 0x4000000 as well, unless
// the player is not armed (condition2 0xc0); the result of that check is 2
// when pad bit 0x400000 is held and the carried object lacks attribute bit
// 47. The function always returns 0.

#include "include/vu0.h"

class classCHARACTER;

class MOTION {
public:
    virtual void f0(void);
    virtual void f1(void);
    virtual void set(int, int);    // vtable +0x10
};

class classCARRY {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;           // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    MOTION * mpMotion;             // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long mCondition2;     // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char mCarry_flag;       // +0x4ca
    unsigned char _pad_4cb[0x520 - 0x4cb];
    classCARRY * mpCarry;          // +0x520
    unsigned char _pad_524[0x6d0 - 0x524];
    short mCrouch_scr_check_flag;  // +0x6d0
    unsigned char _pad_6d2[0x740 - 0x6d2];
    sceVu0FVECTOR mCrouch_pos;     // +0x740
    unsigned char _pad_750[0x7ec - 0x750];
    unsigned int mPad;             // +0x7ec
};

extern unsigned int DAT_005233a4;

extern "C" int com_wep_ex_motion_calc(classCHARACTER *, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);

inline int crouch_turn_check(classPLAYER * pPl)
{
    classCARRY * pCarry = pPl->mpCarry;
    unsigned int pad = pPl->mPad;

    if (pad & 0x10000) {
        if (!(pPl->mCondition2 & 0xc0)) {
            return 1;
        }
        if (!(pad & 0x400000) || (pCarry && (pCarry->mAttr & 0x800000000000UL))) {
            return 1;
        }
        return 2;
    }
    return 0;
}

unsigned int Pl_move_crouch(classPLAYER * pPl)
{
    unsigned int cam_flag;
    unsigned int ret_flag = 0;

    if (!pPl->mCrouch_scr_check_flag) {
        cam_flag = 0x2030;
    } else {
        cam_flag = 0x2020;
        sceVu0CopyVector(pPl->mCrouch_pos, pPl->mpMtx[8][0]);
    }
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pPl, com_wep_ex_motion_calc((classCHARACTER *)pPl, 0), 0);
        if (pPl->mCarry_flag) {
            pPl->mpMotion->set(2749, 64);
        } else {
            pPl->mpMotion->set(2591, 64);
        }
        pPl->mRno2++;
    case 1:
        break;
    }
    if (crouch_turn_check(pPl)) {
        if (!pPl->mCrouch_scr_check_flag) {
            cam_flag &= ~0x2000;
        }
        pPl->mCondition |= 0x4000001;
    } else {
        pPl->mCondition |= 1;
    }
    pPl->mCondition |= 0x80;
    DAT_005233a4 = cam_flag;
    return ret_flag;
}

#endif
