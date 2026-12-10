// Recovered from pl_common.cpp: Pl_move_crouch_stepwalk at 0x1650f0, 1076 bytes.
// Pl_move_crouch_stepwalk

#ifndef RECOVERED_PL_MOVE_CROUCH_STEPWALK_CPP
#define RECOVERED_PL_MOVE_CROUCH_STEPWALK_CPP

#include "include/vu0.h"

class classMOTION_SPLINE;
class classCHARACTER;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual void f1(void);
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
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
    unsigned char _pad_4cb[0x6bc - 0x4cb];
    short mStick_dir;              // +0x6bc
    unsigned char _pad_6be[0x6d0 - 0x6be];
    short mCrouch_scr_check_flag;  // +0x6d0
    unsigned char _pad_6d2[0x740 - 0x6d2];
    sceVu0FVECTOR mCrouch_pos;     // +0x740
};

extern unsigned int DAT_005233a4;

extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
extern "C" int com_wep_ex_motion_calc(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void com_motion_rate_set(classPLAYER *, float, unsigned int);

unsigned int Pl_move_crouch_stepwalk(classPLAYER * pPl)
{
    unsigned int ret_flag = 0;
    unsigned int d0;
    unsigned int frame0;
    unsigned int frame1;
    unsigned int frame2;
    unsigned int attr0;
    unsigned int attr1;
    float rate0;

    if (!pPl->mCrouch_scr_check_flag) {
        DAT_005233a4 = 33;
    } else {
        DAT_005233a4 = 0x2020;
        sceVu0CopyVector(pPl->mCrouch_pos, pPl->mpMtx[8][0]);
    }
    d0 = ((pPl->mDir_y - pPl->mStick_dir) & 0xfff) >> 10;
    if (pPl->mRno2 == 0) {
        switch (d0) {
        case 0:
            frame0 = 0;
            frame1 = 0;
            break;
        case 2:
            frame0 = 0;
            frame1 = 10;
            break;
        case 1:
        case 3:
            frame0 = 15;
            frame1 = 55;
            break;
        }
        pPl->mRno2++;
        pPl->mRno3 = 255;
    } else {
        frame0 = frame_no_get((classMOTION_SPLINE *)pPl->mpMotion, 0);
        frame1 = frame_no_get((classMOTION_SPLINE *)pPl->mpMotion, 2);
    }
    frame2 = frame_no_max_get((classMOTION_SPLINE *)pPl->mpMotion, 0);
    attr1 = attr0 = 0x4000;
    switch (d0) {
    case 0:
        attr0 = 64;
        attr1 = 1026;
        if (pPl->mRno3 == 1) {
            attr1 |= 0x10;
            frame0 = frame1 + frame2 / 2;
        }
        if (pPl->mRno3 == 3) {
            attr0 |= 0x10;
            frame1 = frame0 + frame2 / 2;
        }
        rate0 = (float)((pPl->mDir_y - pPl->mStick_dir) & 0xfff) / 1024.0f;
        break;
    case 1:
        attr0 = 192;
        attr1 = 1026;
        if (pPl->mRno3 == 0) {
            frame0 = frame2 - frame1;
            attr1 |= 0x10;
        }
        if (pPl->mRno3 == 2) {
            frame1 = frame2 - frame0;
            attr0 |= 0x10;
        }
        rate0 = (float)(2048 - ((pPl->mDir_y - pPl->mStick_dir) & 0xfff)) / 1024.0f;
        break;
    case 2:
        attr0 = 192;
        attr1 = 1154;
        if (pPl->mRno3 == 1) {
            attr0 |= 0x10;
            frame1 = frame0 + frame2 / 2;
        }
        if (pPl->mRno3 == 3) {
            attr1 |= 0x10;
            frame0 = frame1 + frame2 / 2;
        }
        rate0 = (float)(((pPl->mDir_y - pPl->mStick_dir) & 0xfff) - 2048) / 1024.0f;
        break;
    case 3:
        attr0 = 64;
        attr1 = 1154;
        if (pPl->mRno3 == 0) {
            frame1 = frame2 - frame0;
            attr0 |= 0x10;
        }
        if (pPl->mRno3 == 2) {
            frame0 = frame2 - frame1;
            attr1 |= 0x10;
        }
        rate0 = (float)(4096 - ((pPl->mDir_y - pPl->mStick_dir) & 0xfff)) / 1024.0f;
        break;
    }
    if (frame0 >= frame2) frame0 -= frame2;
    if (frame1 >= frame2) frame1 -= frame2;
    if (pPl->mRno3 != d0) {
        pPl->mRno3 = d0;
        com_wep_ex_motion_set(pPl, com_wep_ex_motion_calc(pPl, 0), 0);
        if (pPl->mCarry_flag) {
            pPl->mpMotion->set(frame0 << 16 | 0xabe, attr0);
            pPl->mpMotion->set(frame1 << 16 | 0xabf, attr1 | 4);
        } else {
            pPl->mpMotion->set(frame0 << 16 | 0xa20, attr0);
            pPl->mpMotion->set(frame1 << 16 | 0xa23, attr1 | 4);
        }
    }
    com_motion_rate_set(pPl, rate0, 2);
    pPl->mCondition |= 0x4000084;
    return ret_flag;
}

#endif
