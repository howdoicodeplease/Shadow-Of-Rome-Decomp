// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail c_efc03.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Recovered from c_efc03.cpp: efc_set_kfrm_gen_sub_move at 0x177bc0, 1324 bytes.
// Per-frame move of a keyframed sub-generator: the sub-generator twin of
// efc_set_kfrm_mass_polygon_move. Runs the common sub move (flagging the
// sub dead when it fails), advances the rotation, then blends the size
// (track 0) and the speed scale (track 1) by the keyframe rate and moves
// the sub along its direction (plus wind and its drift).

#ifndef RECOVERED_EFC_SET_KFRM_GEN_SUB_MOVE_CPP
#define RECOVERED_EFC_SET_KFRM_GEN_SUB_MOVE_CPP

#include "include/vu0.h"

struct EFC_SET_KFRM_PARAM {
    unsigned short mKey[2];         // +0x0
    unsigned short mSize0;          // +0x4
    unsigned short mSize1;          // +0x6
    float mSpd0;                    // +0x8
    float mSpd1;                    // +0xc
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mSize;           // +0x24
    short mRot;                     // +0x26
    unsigned char _pad_28[0x50 - 0x28];
    sceVu0FVECTOR mPos;             // +0x50
    EFC_SET_KFRM_PARAM mParam;      // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    sceVu0FVECTOR mAdd;             // +0x80
    unsigned char _pad_90[0x9e - 0x90];
    short mRot_add;                 // +0x9e
    unsigned char _pad_a0[0xac - 0xa0];
    unsigned char mFrame[2];        // +0xac
    unsigned int efc_set_generator_sub_move_common(void);
    void efc_set_kfrm_gen_sub_move(void);
};

extern float DAT_004232f0[4096];
extern sceVu0FVECTOR DAT_004e74d0;

extern "C" void sceVu0ScaleVector(float *v0, float *v1, float t);

static inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float COS(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

#define SPR_VEC ((float *)0x70000000)

void classEFC_SET_GENERATOR_SUB::efc_set_kfrm_gen_sub_move(void)
{
    EFC_SET_KFRM_PARAM * pParam;
    unsigned int ctr;
    float rate;
    float speed;

    if (!efc_set_generator_sub_move_common()) {
        mStatus |= 0x8000;
        return;
    }
    mRot = (unsigned short)(mRot + mRot_add) & 0xfff;
    pParam = &mParam;
    for (ctr = 0; ctr < 2; ctr++) {
        if (mFrame[ctr] < 255) {
            unsigned short key = pParam->mKey[(unsigned char)ctr];
            unsigned char frame = mFrame[ctr];
            unsigned char start;
            unsigned char end;
            if (!((key >> 15) & 1)) {
                start = 0;
                end = (key >> 8) & 0x7f;
            } else {
                start = key & 0x3f;
                end = (key >> 8) & 0x7f;
            }
            if (frame <= start) {
                rate = 0.0f;
            } else if (frame >= end) {
                rate = 1.0f;
            } else {
                rate = (float)(frame - start) / (float)(end - start);
                switch ((key >> 6) & 3) {
                case 1:
                    rate = SIN((unsigned int)(1024.0f * rate));
                    break;
                case 2:
                    rate = 1.0f - COS((unsigned int)(1024.0f * rate));
                    break;
                case 3:
                    rate = 0.5 - 0.5 * COS((unsigned int)(2048.0f * rate));
                    break;
                }
            }
            mFrame[ctr]++;
        } else {
            rate = 1.0f;
        }
        if (ctr == 0) {
            if (rate == 0.0f) {
                mSize = pParam->mSize0;
            } else if (rate == 1.0f) {
                mSize = pParam->mSize1;
            } else {
                mSize = (unsigned int)((float)pParam->mSize0 * (1.0f - rate) + (float)pParam->mSize1 * rate);
            }
        } else {
            if (rate == 0.0f) {
                speed = pParam->mSpd0;
            } else if (rate == 1.0f) {
                speed = pParam->mSpd1;
            } else {
                speed = pParam->mSpd0 * (1.0f - rate) + pParam->mSpd1 * rate;
            }
            sceVu0ScaleVector(SPR_VEC, mSpd, speed);
            if (mStatus & 0x20) {
                Vu0AddVector(SPR_VEC, SPR_VEC, DAT_004e74d0);
            }
            Vu0AddVector(SPR_VEC, SPR_VEC, mAdd);
            Vu0AddVector(mPos, mPos, SPR_VEC);
        }
    }
}

#endif
