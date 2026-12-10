// Recovered from pl_common.cpp: Pl_move_crouch_walk at 0x165530, 516 bytes.
// Pl_move_crouch_walk

#ifndef RECOVERED_PL_MOVE_CROUCH_WALK_CPP
#define RECOVERED_PL_MOVE_CROUCH_WALK_CPP

// Recovered from pl_common.cpp: Pl_move_crouch_walk at 0x165530, 516
// bytes. The player walking while crouched. The camera gets the crouch
// flags, and unless the crouch scroll check is on it keeps the root
// joint's matrix row as its crouch point. The first frame starts the
// crouch walk motion (a different one while carrying), with motion flags
// 80, or 208 in sub-state 1. In sub-state 0 the player then
// turns toward the stick: at a fixed rate normally, or by a 64th of the
// remaining turn in first-person view or while the scroll check is on.

#include "include/vu0.h"

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual void f1(void);
    virtual void set(int, int);    // vtable +0x10
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0xb0 - 0x28];
    short mDir_x;                  // +0xb0
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_BASE * mpMotion;   // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char mCarry_flag;       // +0x4ca
    unsigned char _pad_4cb[0x5d8 - 0x4cb];
    unsigned char mCamera_fps_mode; // +0x5d8
    unsigned char _pad_5d9[0x6bc - 0x5d9];
    short mStick_dir;              // +0x6bc
    unsigned char _pad_6be[0x6d0 - 0x6be];
    short mCrouch_scr_check_flag;  // +0x6d0
    unsigned char _pad_6d2[0x740 - 0x6d2];
    sceVu0FVECTOR mCrouch_pos;     // +0x740
};

extern unsigned int DAT_005233a4;

extern "C" int Dir_move(short *, short, short);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_move_crouch_walk(classPLAYER * pPl)
{
    unsigned int ret_flag = 0;

    if (!pPl->mCrouch_scr_check_flag) {
        DAT_005233a4 = 0x2020;
    } else {
        DAT_005233a4 = 0x2020;
        sceVu0CopyVector(pPl->mCrouch_pos, pPl->mpMtx[8][0]);
    }
    switch (pPl->mRno2) {
    case 0:
        if (!pPl->mRno3) {
            if (pPl->mCarry_flag) {
                pPl->mpMotion->set(2750, 80);
            } else {
                pPl->mpMotion->set(2592, 80);
            }
        } else {
            if (pPl->mCarry_flag) {
                pPl->mpMotion->set(2750, 208);
            } else {
                pPl->mpMotion->set(2592, 208);
            }
        }
        pPl->mRno2++;
    case 1:
        if (!pPl->mRno3) {
            if (!pPl->mCrouch_scr_check_flag && !pPl->mCamera_fps_mode) {
                Dir_move(&pPl->mDir_y, pPl->mStick_dir, 64);
            } else {
                Dir_move(&pPl->mDir_y, pPl->mStick_dir,
                         ABS(Dir_diff_get(pPl->mDir_y, pPl->mStick_dir) / 64));
            }
        }
        break;
    }
    pPl->mCondition |= 0x84;
    return ret_flag;
}

#endif
