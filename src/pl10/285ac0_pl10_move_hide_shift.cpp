// Recovered from pl10.cpp: pl10_move_hide_shift at 0x285ac0, 1084 bytes.
// pl10_move_hide_shift

#ifndef RECOVERED_PL10_MOVE_HIDE_SHIFT_CPP
#define RECOVERED_PL10_MOVE_HIDE_SHIFT_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void set(int, int);
};

struct OBJ_POS {
    sceVu0FMATRIX mMat;            // +0x00 (row 3 at +0x30)
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition; // +0x20
    unsigned long mCondition1; // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    sceVu0FVECTOR mPos;           // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                 // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x588 - 0x220];
    struct {
        unsigned char _pad_0[0x30];
        sceVu0FVECTOR mPos;       // +0x30
    } * mpHide;                   // +0x588
    unsigned char _pad_58c[0x7b0 - 0x58c];
    int mHide_dir_y; // +0x7b0
};

extern short DAT_004b0dc8[3] __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

unsigned int pl10_move_hide_shift(classPLAYER * pPl)
{
    unsigned int ret_flag;
    unsigned int motion0;
    unsigned int frame0;
    unsigned int frame_no;

    ret_flag = 0;
    if (pPl->mCondition1 & 0x100) {
        *(int *)0x5233a4 = 128;
    } else {
        *(int *)0x5233a4 = 0;
    }
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set(pPl, 4, 230);
        switch (pPl->mRno3) {
        case 0:
            pPl->mRot_y = pPl->mHide_dir_y;
            motion0 = 206;
            frame0 = 0;
            break;
        case 1:
        case 2:
            if (pPl->mRno3 == 1) {
                motion0 = 193;
            } else {
                motion0 = 192;
            }
            frame0 = 0;
            sceVu0CopyVector(pPl->mPos, pPl->mpHide->mPos);
            pPl->mPos[3] = 1.0f;
            pPl->mRot_y = *(int *)((char *)pPl->mpHide + 0x3c) & 0xfff;
            break;
        }
        pPl->mpMotion_spline->set(motion0 | 0xa00 | frame0 << 16, 0x40040);
        pPl->mRno2++;
    case 1:
        if (pPl->mpMotion_spline->end_check(0)) {
            null_dir_y_hosei(pPl->mpMotion_spline, (pPl->mRot_y + DAT_004b0dc8[pPl->mRno3]) & 0xfff);
            move_sub_rotate_y(pPl->mpMotion_spline, DAT_004b0dc8[pPl->mRno3], 0);
            pPl->mpMotion_spline->set(194, 8256);
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0xc00;
            pPl->mCondition |= 0x100;
            if (pPl->mId == 23) {
                se_call(0xa170c00, pPl, pPl->mPos, 0, 0, 0);
            }
            ret_flag = 1;
        } else if (!pPl->mRno3) {
            pPl->mCondition |= 0x200;
        } else {
            pPl->mCondition |= 0xb00;
        }
        break;
    case 2:
        if (!pPl->mRno3) {
            motion0 = 212;
        } else {
            motion0 = 213;
        }
        pPl->mpMotion_spline->set(motion0 | 0xa00, 0x40040);
        pPl->mRno2++;
    case 3:
        if (pPl->mpMotion_spline->end_check(0)) {
            null_dir_y_hosei(pPl->mpMotion_spline, (pPl->mRot_y + 2048) & 0xfff);
            move_sub_rotate_y(pPl->mpMotion_spline, 2048, 0);
            pPl->mpMotion_spline->set(0, 64);
            *(int *)0x5233a4 = 0;
            Pl_wait_param_set(pPl, 0);
            ret_flag = 1;
        } else {
            frame_no = frame_no_get(pPl->mpMotion_spline, 0);
            if (frame_no < 25) {
                pPl->mCondition |= 0xb00;
            } else if (pPl->mId == 23 && frame_no == 28) {
                se_call(0xb170c00, pPl, pPl->mPos, 0, 0, 0);
            }
        }
        break;
    case 4:
        pPl->mpMotion_spline->set(2561, 64);
        pPl->mRno2++;
    case 5:
        if (frame_no_get(pPl->mpMotion_spline, 0) > 5) {
            Pl_wait_param_set(pPl, 0);
            if (pPl->mId == 23) {
                se_call(0xb170c00, pPl, pPl->mPos, 0, 0, 0);
            }
            ret_flag = 1;
        } else {
            pPl->mCondition |= 0x300;
        }
        break;
    }
    pPl->mCondition |= 2;
    return ret_flag;
}

#endif
