// Recovered from pl_common.cpp: Pl_move_ladder at 0x162b40, 2524 bytes.
// Pl_move_ladder

// Pl_move_ladder at 0x162b40, 2524 bytes (pl_common.cpp).

#ifndef RECOVERED_PL_MOVE_LADDER_CPP
#define RECOVERED_PL_MOVE_LADDER_CPP

#include "include/vu0.h"

class classCHARACTER;
class classACT_ATR;
class ACT_ATR_PARAM;

class MOTION {
public:
    virtual void f0(void);
    virtual int f1(int);                             // vtable +0x0c
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
    unsigned char _pad_4[0x34 - 4];
    unsigned int mCommon_attr;      // +0x34
};

struct LADDER_ATR {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30 (w holds the direction)
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];           // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    MOTION * mpMotion;              // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x448 - 0x272];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4c8 - 0x450];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x588 - 0x4c9];
    LADDER_ATR * mAct_atr_param;    // +0x588
    unsigned char _pad_58c[0x7df - 0x58c];
    unsigned char mStick_y;         // +0x7df
};

extern unsigned int DAT_004b1c04 __attribute__((section(".sdata")));
extern unsigned int DAT_005233a4;
extern classACT_ATR DAT_004e8080;

#define track0 DAT_004b1c04

extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void move_sub_rotate_y(MOTION *, short, unsigned int);
extern "C" void frame_add_set(MOTION *, int, unsigned int);
extern "C" unsigned int frame_no_get(MOTION *, unsigned int);
extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_foot_efc(float *, unsigned int, unsigned int);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" int Get_sndatr_id(unsigned char (*)[4], float *, float);

#define FOOT_SE(jnt, se)                                                    \
    {                                                                       \
        foot_offset[0] = 0.0f;                                              \
        foot_offset[1] = -7.0f;                                             \
        foot_offset[2] = 0.0f;                                              \
        foot_offset[3] = 1.0f;                                              \
        sceVu0ApplyMatrix(pos, pPl->mpMtx[jnt], foot_offset);               \
        se_call(((se) << 24) | 0xa0800, pPl, pos, 0, 0, 0);                 \
        Set_foot_efc(pos, 10, 1);                                           \
    }

#define FOOT_SE_ATR(jnt, se)                                                \
    {                                                                       \
        foot_offset[0] = 0.0f;                                              \
        foot_offset[1] = -7.0f;                                             \
        foot_offset[2] = 0.0f;                                              \
        foot_offset[3] = 1.0f;                                              \
        sceVu0ApplyMatrix(pos, pPl->mpMtx[jnt], foot_offset);               \
        Get_sndatr_id(sndatr, pos, 5.0f);                                  \
        se_call((sndatr[0][0] << 16) | ((se) << 24) | 0x800, pPl, pos, 0, 0, 0); \
        Set_foot_efc(pos, sndatr[0][0], 1);                                    \
    }

unsigned int Pl_move_ladder(classPLAYER * pPl)
{
    ACT_ATR_PARAM * act_atr_param;
    unsigned int ret_flag = 0;
    int data;
    unsigned int frame_no;
    sceVu0FVECTOR foot_offset;
    sceVu0FVECTOR pos;
    unsigned char sndatr[4][4];
    unsigned short frame0;
    unsigned short frame1;
    unsigned char jnt_no;
    unsigned char se_no;

    DAT_005233a4 = 0;
    switch (pPl->mRno2) {
    case 0:
        if (!(pPl->mAttribute & 0xc0)) {
            com_wep_ex_motion_set(pPl, 4, 5);
        } else {
            com_wep_ex_motion_set(pPl, 4, 229);
        }
        if (!pPl->mRno3) {
            track0 = 0;
            pPl->mTimer0 = 0;
        } else {
            track0 = 4;
            pPl->mTimer0 = 1;
        }
        pPl->mpMotion->set((track0 << 28) | 0xb6, 0x40040);
        pPl->mpMotion->mCommon_attr |= 8;
        sceVu0CopyVector(pPl->mPos, pPl->mAct_atr_param->mPos);
        pPl->mPos[3] = 1.0f;
        pPl->mDir_y = (*(int *)&pPl->mAct_atr_param->mPos[3] + 2048) & 0xfff;
        move_sub_rotate_y(pPl->mpMotion, 2048, 0);
        pPl->mJump_flag = 2;
        pPl->mRno2 = 1;
    case 1:
    case 2:
        if (pPl->mpMotion->f1(0)) {
            frame_add_set(pPl->mpMotion, 0, 0);
            pPl->mTimer0 ^= 1;
            pPl->mRno2 = 3;
            break;
        }
        switch (track0 & 0xf) {
        case 0:
            frame_no = frame_no_get(pPl->mpMotion, 0);
            switch (pPl->mId & 0xf0) {
            case 0:
                frame0 = 32;
                frame1 = 54;
                break;
            case 0x10:
                frame0 = 78;
                frame1 = 41;
                break;
            default:
                frame1 = frame0 = 0xffff;
                break;
            }
            if (frame_no == frame0) FOOT_SE(3, 3);
            if (frame_no == frame1) FOOT_SE(6, 4);
            break;
        case 1:
            frame_no = frame_no_get(pPl->mpMotion, 0);
            switch (pPl->mId & 0xf0) {
            case 0:
                frame0 = 57;
                frame1 = 84;
                se_no = jnt_no = 3;
                break;
            case 0x10:
                frame0 = 81;
                frame1 = 110;
                jnt_no = 6;
                se_no = 4;
                break;
            default:
                frame1 = frame0 = 0xffff;
                jnt_no = 0;
                se_no = 0;
                break;
            }
            if (track0 & 0x80) {
                if (frame_no == frame0) FOOT_SE(jnt_no, se_no);
            } else {
                if (frame_no == frame1) FOOT_SE(jnt_no, se_no);
            }
            break;
        case 2:
            frame_no = frame_no_get(pPl->mpMotion, 0);
            switch (pPl->mId & 0xf0) {
            case 0:
                frame0 = 87;
                frame1 = 114;
                jnt_no = 6;
                se_no = 4;
                break;
            case 0x10:
                frame0 = 113;
                frame1 = 141;
                se_no = jnt_no = 3;
                break;
            default:
                frame1 = frame0 = 0xffff;
                break;
            }
            if (track0 & 0x80) {
                if (frame_no == frame0) FOOT_SE(jnt_no, se_no);
            } else {
                if (frame_no == frame1) FOOT_SE(jnt_no, se_no);
            }
            break;
        }
        break;
    case 3:
        data = pPl->mStick_y - 128;
        if ((data < 0 ? -data : data) > 80) {
            if (data < 0 && (act_atr_param = act_atr_check(&DAT_004e8080, 0, 2, 0, 255))) {
                pPl->mpMotion->set(0x300000b6, 0x40040);
                pPl->mpMotion->mCommon_attr |= 8;
                pPl->mRno2 = 4;
                track0 = 3;
            } else if (data > 0 && (act_atr_param = act_atr_check(&DAT_004e8080, 0, 2, 1, 255))) {
                pPl->mpMotion->set(0xfff00b6, 0x400c0);
                pPl->mpMotion->mCommon_attr |= 8;
                pPl->mRno2 = 4;
                track0 = 0;
            } else {
                if (data > 0) {
                    if (!pPl->mTimer0) {
                        track0 = 1;
                    } else {
                        track0 = 2;
                    }
                    pPl->mpMotion->set((track0 << 28) | 0xfff00b6, 0x400c0);
                    track0 |= 0x80;
                } else {
                    if (!pPl->mTimer0) {
                        track0 = 2;
                    } else {
                        track0 = 1;
                    }
                    pPl->mpMotion->set((track0 << 28) | 0xb6, 0x40040);
                }
                pPl->mpMotion->mCommon_attr |= 8;
                pPl->mRno2 = 2;
            }
        }
        break;
    case 4:
        if (pPl->mpMotion->f1(0)) {
            Pl_wait_param_set(pPl, 0);
            pPl->mJump_flag = 0;
            break;
        }
        if (track0) break;
        frame_no = frame_no_get(pPl->mpMotion, 0);
        switch (pPl->mId & 0xf0) {
        case 0:
            frame0 = 8;
            frame1 = 27;
            break;
        case 0x10:
            frame0 = 37;
            frame1 = 2;
            break;
        default:
            frame1 = frame0 = 0xffff;
            break;
        }
        if (frame_no == frame0) FOOT_SE_ATR(3, 3);
        if (frame_no == frame1) FOOT_SE_ATR(6, 4);
        break;
    }
    pPl->mCondition |= 0x20;
    return ret_flag;
}

#endif
