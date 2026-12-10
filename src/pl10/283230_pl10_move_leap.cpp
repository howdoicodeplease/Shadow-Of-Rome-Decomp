// Recovered from pl10.cpp: pl10_move_leap at 0x283230, 1664 bytes.
// fable2 clean C

// Recovered from pl10.cpp: pl10_move_leap at 0x283230, 1664 bytes.
// pl10 climbing over or dropping from a ledge: snap to the ledge line (with a
// wall probe so the landing spot is clear), play the climb, then stand or fall.

#ifndef RECOVERED_PL10_MOVE_LEAP_CPP
#define RECOVERED_PL10_MOVE_LEAP_CPP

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
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag;      // +0x4cd
    unsigned char _pad_4ce[0x588 - 0x4ce];
    int * mpHang;                  // +0x588
};

extern classADJ_SCR_LINE * DAT_004bd960;
extern unsigned int DAT_005233a4;
extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

extern "C" int Pl_run_ck(classPLAYER *);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, int, int);
extern "C" int Dir_diff_get(int, int);
extern "C" void Calc_point_for_line(float *, float *, float *, float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_LINE *, int, float *, float *, float *, int);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" int Pl_check_cancel_common(classPLAYER *, int);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Pos_set(classPLAYER *, float, float, float);
extern "C" void Pl_damage_result_check_sub(classPLAYER *, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl10_move_leap(classPLAYER * pPl)
{
    unsigned int rno3;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0FVECTOR spos;
    float pl_rad;
    float rad_cos;
    float rad_sin;
    unsigned int atr_deg;
    unsigned int ret_flag;
    int frame;

    atr_deg = pPl->mpHang[15];
    rno3 = pPl->mRno3;
    DAT_005233a4 = 1;
    ret_flag = 0;
    switch (pPl->mRno2) {
    case 0:
        frame = Pl_run_ck(pPl) ? 10 : 0;
        switch (rno3) {
        case 0:
            pPl->mpMotion_spline->set(2815, 0x40040);
            pPl->mPos[0] = ((float *)pPl->mpHang)[12] + 30.0f * SIN(pPl->mRot_y);
            pPl->mPos[2] = ((float *)pPl->mpHang)[14] + 30.0f * COS(pPl->mRot_y);
            break;
        case 1:
            pPl->mpMotion_spline->set(frame << 16 | 0xafe, 0x40040);
            Dir_move(&pPl->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2],
                ((float *)pPl->mpHang)[12], ((float *)pPl->mpHang)[14]), 2048);
            pPl->mPos[0] = ((float *)pPl->mpHang)[12] - 100.0f * SIN(pPl->mRot_y);
            pPl->mPos[2] = ((float *)pPl->mpHang)[14] - 100.0f * COS(pPl->mRot_y);
            pPl->mRot_y = (pPl->mRot_y + 64) & 0xfff;
            break;
        case 2:
        case 3:
            pPl->mpMotion_spline->set(frame << 16 | 0xaff, 0x40040);
            pl_rad = 45.0f;
            if (ABS(Dir_diff_get(pPl->mRot_y, atr_deg)) > 1024) {
                rad_cos = pl_rad * COS(atr_deg);
                rad_sin = pl_rad * SIN(atr_deg);
                pPl->mRot_y = (atr_deg + 1920) & 0xfff;
            } else {
                rad_cos = -pl_rad * COS(atr_deg);
                rad_sin = -pl_rad * SIN(atr_deg);
                pPl->mRot_y = (atr_deg + 3968) & 0xfff;
            }
            v0[0] = ((float *)pPl->mpHang)[12];
            v0[1] = pPl->mPos[1];
            v0[2] = ((float *)pPl->mpHang)[14];
            v0[3] = 0.0f;
            v1[0] = v0[0] - rad_cos;
            v1[1] = v0[1];
            v1[2] = v0[2] + rad_sin;
            v1[3] = 0.0f;
            Calc_point_for_line(pos, v0, v1, pPl->mPos);
            v1[0] = pos[0] - rad_sin;
            v1[2] = pos[2] - rad_cos;
            v2[0] = v1[0] + rad_cos;
            v2[1] = v1[1];
            v2[2] = v1[2] - rad_sin;
            v2[3] = 0.0f;
            v1[0] -= rad_cos;
            v1[2] += rad_sin;
            if (Adj_scr_line_check(DAT_004bd960, 265, v2, v1, spos, 0) & 1) {
                v1[0] = spos[0] + rad_sin;
                v1[2] = spos[2] + rad_cos;
                v2[0] = v1[0] - v0[0];
                v2[1] = 0.0f;
                v2[2] = v1[2] - v0[2];
                sceVu0Normalize(v2, v2);
                pos[0] = v1[0] - pl_rad * v2[0];
                pos[2] = v1[2] - pl_rad * v2[2];
            }
            pPl->mPos[0] = pos[0] + rad_sin;
            pPl->mPos[2] = pos[2] + rad_cos;
            break;
        }
        pPl->mpMotion_spline->mAttr |= 8;
        pPl->mMuteki_flag = -1;
        pPl->mJump_flag = 4;
        pPl->mRno2++;
    case 1:
        switch (rno3) {
        case 0:
        case 1:
        case 3:
            if (pPl->mpMotion_spline->end_check(0) || Pl_check_cancel_common(pPl, 0)) {
                if (rno3 != 1) {
                    Pl_wait_param_set(pPl, 0);
                } else {
                    null_dir_y_hosei(pPl->mpMotion_spline, (pPl->mRot_y + 2048) & 0xfff);
                    move_sub_rotate_y(pPl->mpMotion_spline, 2048, 0);
                    pPl->mpMotion_spline->set(2560, 64);
                    pPl->mPos[0] = ((float *)pPl->mpHang)[12];
                    pPl->mPos[2] = ((float *)pPl->mpHang)[14];
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2600;
                }
                pPl->mMuteki_flag = 0;
                pPl->mJump_flag = 0;
                ret_flag = 1;
            }
            break;
        case 2:
            if (frame_no_get(pPl->mpMotion_spline, 0) > 44) {
                pPl->mpMotion_spline->set(1021, 64);
                pPl->mSpd_y = -5.0f;
                Pos_set(pPl, 0.0f, pPl->mSpd_y, 0.0f);
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2003d00;
                Pl_damage_result_check_sub(pPl, -1);
                pPl->mMuteki_flag = 0;
                ret_flag = 1;
                pPl->mJump_flag = 1;
            }
            break;
        }
        break;
    }
    pPl->mCondition |= 0x10002;
    return ret_flag;
}

#endif
