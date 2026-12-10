// Recovered from pl10.cpp: pl10_move_hang at 0x283c60, 1528 bytes.
// pl10_move_hang

#ifndef RECOVERED_PL10_MOVE_HANG_CPP
#define RECOVERED_PL10_MOVE_HANG_CPP

// pl10_move_hang at 0x283c60, 1528 bytes.

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void set(int, int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;            // +0x34
};

class classADJ_SCR_LINE;


class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                  // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mSpd_y;                  // +0x244
    unsigned char _pad_248[0x270 - 0x248];
    short mTimer;                  // +0x270
    unsigned char _pad_272[0x4c8 - 0x272];
    signed char mJump_flag;        // +0x4c8
    unsigned char _pad_4c9[0x588 - 0x4c9];
    int * mpHang;                  // +0x588
};

extern classADJ_SCR_LINE * DAT_004bd960;
extern float DAT_00526a90[4];
extern float DAT_004232f0[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void Calc_point_for_line(float *, float *, float *, float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_LINE *, int, float *, float *, float *, int);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Pos_set(classPLAYER *, float, float, float);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);

unsigned int pl10_move_hang(classPLAYER * pPl)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0FVECTOR spos;
    float pl_rad;
    float rad_cos;
    float rad_sin;
    float floor_h;
    unsigned int atr_deg;
    unsigned int ret_flag;
    unsigned int motion0;

    atr_deg = pPl->mpHang[15];
    *(int *)0x5233a4 = 0;
    ret_flag = 0;
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set(pPl, 4, 232);
        pl_rad = 45.0f;
        if (pPl->mRno3 == 0) {
            motion0 = 224;
            rad_cos = pl_rad * COS(atr_deg);
            rad_sin = pl_rad * SIN(atr_deg);
            floor_h = 300.0f;
            pPl->mRot_y = (atr_deg + 2048) & 0xfff;
        } else {
            motion0 = 228;
            rad_cos = -pl_rad * COS(atr_deg);
            rad_sin = -pl_rad * SIN(atr_deg);
            floor_h = -200.0f;
            pPl->mRot_y = atr_deg & 0xfff;
        }
        v0[0] = ((float *)pPl->mpHang)[12];
        v0[1] = pPl->mPos[1];
        v0[2] = ((float *)pPl->mpHang)[14];
        v0[3] = 0.0f;
        v1[0] = v0[0] - rad_cos;
        v1[1] = v0[1];
        v1[2] = v0[2] + rad_sin;
        v1[3] = 0.0f;
        Calc_point_for_line(DAT_00526a90, v0, v1, pPl->mPos);
        v2[3] = 0.0f;
        v1[0] = DAT_00526a90[0] - rad_sin;
        v1[1] += floor_h;
        v1[2] = DAT_00526a90[2] - rad_cos;
        v2[0] = v1[0] + rad_cos;
        v2[1] = v1[1];
        v2[2] = v1[2] - rad_sin;
        v1[0] -= rad_cos;
        v1[2] += rad_sin;
        if (Adj_scr_line_check(DAT_004bd960, 265, v2, v1, spos, 0) & 1) {
            v1[0] = spos[0] + rad_sin;
            v1[1] -= floor_h;
            v1[2] = spos[2] + rad_cos;
            v2[0] = v1[0] - v0[0];
            v2[1] = 0.0f;
            v2[2] = v1[2] - v0[2];
            sceVu0Normalize(v2, v2);
            DAT_00526a90[0] = v1[0] - pl_rad * v2[0];
            DAT_00526a90[2] = v1[2] - pl_rad * v2[2];
        }
        pPl->mPos[0] = DAT_00526a90[0] + rad_sin;
        pPl->mPos[2] = DAT_00526a90[2] + rad_cos;
        pPl->mpMotion_spline->set(motion0 | 0xa00, 0x40040);
        pPl->mpMotion_spline->mAttr |= 8;
        pPl->mJump_flag = 2;
        pPl->mRno2++;
    case 1:
        if (pPl->mRno3 == 0) {
            if (frame_no_get(pPl->mpMotion_spline, 0) > 40)
                pPl->mRno2++;
        } else if (pPl->mpMotion_spline->end_check(0)) {
            pPl->mRot_y = (pPl->mRot_y + 2048) & 0xfff;
            move_sub_rotate_y(pPl->mpMotion_spline, 2048, 0);
            pPl->mRno2++;
        }
        if (pPl->mRno2 != 1) {
            sceVu0CopyVector(DAT_00526a90, pPl->mPos);
            pPl->mpMotion_spline->set(225, 64);
            pPl->mpMotion_spline->mAttr |= 8;
            pPl->mTimer = RAND_STEP() % 128 + 300;
        }
        break;
    case 2:
    case 3:
        if (pPl->mRno3 == 0) {
            motion0 = 227;
            pPl->mRno2 = 5;
            pPl->mRno3 = 0;
        } else {
            pPl->mSpd_y = 0.0f;
            pPl->mJump_flag = 1;
            motion0 = 229;
            pPl->mRno2 = 4;
            pPl->mRno3 = 1;
        }
        pPl->mpMotion_spline->set(motion0, 64);
        pPl->mpMotion_spline->mAttr |= 8;
        break;
    case 4:
        if (pPl->mpMotion_spline->end_check(0))
            frame_add_set(pPl->mpMotion_spline, 0, 0);
        if (pPl->mJump_flag == 0) {
            pPl->mpMotion_spline->set(230, 0x40040);
            pPl->mpMotion_spline->mAttr |= 8;
            pPl->mRno2 = 5;
        } else {
            Pos_set(pPl, 0.0f, pPl->mSpd_y, 0.0f);
            pPl->mSpd_y -= 0.8f;
        }
        break;
    case 5:
        if (pPl->mpMotion_spline->end_check(0)) {
            Pl_wait_param_set(pPl, 0);
            pPl->mJump_flag = 0;
            ret_flag = 1;
        }
        break;
    }
    motion0 = motion_no_get(pPl->mpMotion_spline, 0);
    if (motion0 == 228) {
        pPl->mCondition |= 0x8001;
    } else if (motion0 == 229 || motion0 == 230) {
        pPl->mCondition |= 1;
    } else {
        pPl->mCondition |= 0x4001;
    }
    return ret_flag;
}

#endif
