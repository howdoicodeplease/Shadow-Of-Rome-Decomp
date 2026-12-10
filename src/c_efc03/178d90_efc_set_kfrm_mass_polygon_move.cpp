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

// Recovered from c_efc03.cpp: efc_set_kfrm_mass_polygon_move at 0x178d90, 1316 bytes.
// Per-frame move of a keyframed mass-polygon packet: runs the common move,
// advances the rotation, then for each of the two keyframe tracks works out
// the blend rate for the track's frame counter (linear, sine, 1 - cosine or
// a cosine ease, by the key's type bits) and steps the counter. Track 0
// blends the packet's size; track 1 blends the speed scale and moves the
// packet along its direction (plus wind and its drift).

#ifndef RECOVERED_EFC_SET_KFRM_MASS_POLYGON_MOVE_CPP
#define RECOVERED_EFC_SET_KFRM_MASS_POLYGON_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_SET_KFRM_PARAM {
    unsigned short mKey[2];         // +0x0
    unsigned short mSize0;          // +0x4
    unsigned short mSize1;          // +0x6
    float mSpd0;                    // +0x8
    float mSpd1;                    // +0xc
};

struct EFC_PCKT_GEN_POLYGON;

struct EFC_PCKT_KFRM_MASS_POLYGON {
    unsigned char _pad_0[0x1c];
    unsigned short mSize;           // +0x1c
    short mRot;                     // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mSpd;             // +0x30
    sceVu0FVECTOR mAdd;             // +0x40
    unsigned char _pad_50;
    unsigned char mFlag;            // +0x51
    unsigned char _pad_52[0xc];
    short mRot_add;                 // +0x5e
    unsigned char mFrame[2];        // +0x60
    unsigned char _pad_62[0xe];
    EFC_SET_KFRM_PARAM mParam;      // +0x70
};

extern float DAT_004232f0[4096];
extern sceVu0FVECTOR DAT_004e74d0;

unsigned int efc_set_pckt_gen_polygon_move_common(EFC_PCKT_GEN_POLYGON *);
extern "C" void sceVu0ScaleVector(float *v0, float *v1, float t);

static inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float COS(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

#define SPR_VEC ((float *)0x70000000)

unsigned int efc_set_kfrm_mass_polygon_move(EFC_PCKT_HEAD * pHead)
{
    EFC_PCKT_KFRM_MASS_POLYGON * pPckt = (EFC_PCKT_KFRM_MASS_POLYGON *)pHead;
    EFC_SET_KFRM_PARAM * pParam;
    unsigned int ctr;
    float rate;
    float speed;

    if (!efc_set_pckt_gen_polygon_move_common((EFC_PCKT_GEN_POLYGON *)pPckt)) {
        return 0;
    }
    pPckt->mRot = (unsigned short)(pPckt->mRot + pPckt->mRot_add) & 0xfff;
    pParam = &pPckt->mParam;
    for (ctr = 0; ctr < 2; ctr++) {
        if (pPckt->mFrame[ctr] < 255) {
            unsigned short key = pParam->mKey[(unsigned char)ctr];
            unsigned char frame = pPckt->mFrame[ctr];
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
            pPckt->mFrame[ctr]++;
        } else {
            rate = 1.0f;
        }
        if (ctr == 0) {
            if (rate == 0.0f) {
                pPckt->mSize = pParam->mSize0;
            } else if (rate == 1.0f) {
                pPckt->mSize = pParam->mSize1;
            } else {
                pPckt->mSize = (unsigned int)((float)pParam->mSize0 * (1.0f - rate) + (float)pParam->mSize1 * rate);
            }
        } else {
            if (rate == 0.0f) {
                speed = pParam->mSpd0;
            } else if (rate == 1.0f) {
                speed = pParam->mSpd1;
            } else {
                speed = pParam->mSpd0 * (1.0f - rate) + pParam->mSpd1 * rate;
            }
            sceVu0ScaleVector(SPR_VEC, pPckt->mSpd, speed);
            if (pPckt->mFlag & 0x10) {
                Vu0AddVector(SPR_VEC, SPR_VEC, DAT_004e74d0);
            }
            Vu0AddVector(SPR_VEC, SPR_VEC, pPckt->mAdd);
            Vu0AddVector(pPckt->mPos, pPckt->mPos, SPR_VEC);
        }
    }
    return 1;
}

#endif
