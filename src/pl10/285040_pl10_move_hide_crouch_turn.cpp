// Recovered from pl10.cpp: pl10_move_hide_crouch_turn at 0x285040, 1004 bytes.
// big10 clean C

#ifndef RECOVERED_PL10_MOVE_HIDE_CROUCH_TURN_CPP
#define RECOVERED_PL10_MOVE_HIDE_CROUCH_TURN_CPP

// pl10_move_hide_crouch_turn at 0x285040 (pl10.cpp). Crouched turn at a
// hiding spot: state 0 starts the quarter-turn motion for the side (or the
// pivot variant, which rotates the player at once), state 1 applies the
// turn to the player and the root joint, snaps the position to 0.1 units
// and either ends the turn or chains the shift motion, state 2 waits for
// the chained motion.

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void set(int, int);
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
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
    unsigned char _pad_b4[0xd0 - 0xb4];
    _JNT_WK *mpJnt;               // +0xd0
    unsigned char _pad_d4[0x21c - 0xd4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTurn_y;                // +0x270
    unsigned char _pad_272[0x7ec - 0x272];
    unsigned int m7ec;            // +0x7ec
};

extern int DAT_005233a4;

extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void Vu0_make_matrix_Y(sceVu0FMATRIX, short);

unsigned int pl10_move_hide_crouch_turn(classPLAYER * pPl)
{
    unsigned int ret_flag;
    sceVu0FMATRIX mat;
    _JNT_WK *pJnt;

    ret_flag = 0;
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set(pPl, 4, 230);
        switch (pPl->mRno3) {
        case 0:
            pPl->mpMotion_spline->set(227, 0x40840);
            pPl->mTurn_y = 3072;
            break;
        case 1:
            pPl->mRot_y = (pPl->mRot_y + 3072) & 0xfff;
            move_sub_rotate_y(pPl->mpMotion_spline, 3072, 0);
            pPl->mpMotion_spline->set(0xfff00e2, 0x408c0);
            pPl->mTurn_y = 0;
            break;
        case 2:
            pPl->mpMotion_spline->set(226, 0x40840);
            pPl->mTurn_y = 1024;
            break;
        case 3:
            pPl->mRot_y = (pPl->mRot_y + 1024) & 0xfff;
            move_sub_rotate_y(pPl->mpMotion_spline, 1024, 0);
            pPl->mpMotion_spline->set(0xfff00e3, 0x408c0);
            pPl->mTurn_y = 0;
            break;
        }
        pPl->mRno2++;
        break;
    case 1:
        if (pPl->mpMotion_spline->end_check(0)) {
            pPl->mRot_y = (pPl->mRot_y + pPl->mTurn_y) & 0xfff;
            move_sub_rotate_y(pPl->mpMotion_spline, pPl->mTurn_y, 0);
            pJnt = pPl->mpJnt;
            Vu0_make_matrix_Y(mat, 4096 - pPl->mTurn_y);
            sceVu0MulMatrix(pJnt->mMat, mat, pJnt->mMat);
            pPl->mpMotion_spline->set(216, 2048);
            pPl->mPos[0] = Vu0IntToFloat(Vu0FloatToInt(Vu0IntToFloat((int)(pPl->mPos[0] * 10.0f + 0.5f)))) / 10.0f;
            pPl->mPos[2] = Vu0IntToFloat(Vu0FloatToInt(Vu0IntToFloat((int)(pPl->mPos[2] * 10.0f + 0.5f)))) / 10.0f;
            switch ((unsigned char)pPl->mRno3) {
            case 0:
            case 3:
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1100;
                ret_flag = 1;
                break;
            case 1:
                pPl->mpMotion_spline->set(2777, 0x40840);
                pPl->mRno2++;
                break;
            case 2:
                pPl->mpMotion_spline->set(2791, 0x40840);
                pPl->mRno2++;
                break;
            }
        }
        break;
    case 2:
        if (pPl->mpMotion_spline->end_check(0)) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1100;
            ret_flag = 1;
        }
        break;
    }
    if (pPl->m7ec & 0x100000) {
        DAT_005233a4 = 224;
        pPl->mCondition |= 0x1b82;
    } else {
        DAT_005233a4 = 168;
        pPl->mCondition |= 0xb82;
    }
    return ret_flag;
}

#endif
