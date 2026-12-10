// Recovered from pl_common.cpp: Pl_move_crouch_move at 0x164ec0, 560 bytes.
// inline_miner clean C

#ifndef RECOVERED_PL_MOVE_CROUCH_MOVE_CPP
#define RECOVERED_PL_MOVE_CROUCH_MOVE_CPP

#include "include/vu0.h"

class classCHARACTER;

class MOTION {
public:
    virtual void f0(void);
    virtual int end_check(int);    // vtable +0x0c
    virtual void set(int, int);    // vtable +0x10
};

class classCARRY {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;           // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x20 - 0x18];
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

extern int Pl_wait_param_set(classPLAYER *, int);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (p)->mRno0 + (v))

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

unsigned int Pl_move_crouch_move(classPLAYER * pPl)
{
    unsigned int cam_flag = 0x2021;
    unsigned int ret_flag = 0;

    switch (pPl->mRno2) {
    case 0:
        if (!pPl->mRno3) {
            if (pPl->mCarry_flag) {
                pPl->mpMotion->set(2748, 0x40040);
            } else {
                pPl->mpMotion->set(2590, 0x40040);
            }
        } else {
            if (pPl->mCarry_flag) {
                pPl->mpMotion->set(0xfff0abc, 0x400c0);
            } else {
                pPl->mpMotion->set(0xfff0a1e, 0x400c0);
            }
        }
        pPl->mRno2++;
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            if (!pPl->mRno3) {
                RNO_SET(pPl, 0x200);
            } else {
                Pl_wait_param_set(pPl, 0);
            }
            ret_flag = 1;
        }
        break;
    }
    if (crouch_turn_check(pPl)) {
        if (!pPl->mCrouch_scr_check_flag) {
            cam_flag &= ~0x2000;
        }
        pPl->mCondition |= 0x4000000;
    }
    pPl->mCondition |= 1;
    DAT_005233a4 = cam_flag;
    return ret_flag;
}

#endif
