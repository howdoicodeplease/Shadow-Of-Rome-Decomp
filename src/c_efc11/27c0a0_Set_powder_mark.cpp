// Recovered from c_efc11.cpp: Set_powder_mark at 0x27c0a0, 524 bytes.
// powder mark; named seed + PRNG macro

#ifndef RECOVERED_SET_POWDER_MARK_CPP
#define RECOVERED_SET_POWDER_MARK_CPP

// Recovered from c_efc11.cpp: Set_powder_mark at 0x27c0a0, 524 bytes.
// Spawns a powder mark on the ground: a random offset of up to 5 units in
// x and z around pos, facing along norm, translucent white with a random
// angle and one of two animation sequences. Returns 1 when it was created.

#include "include/vu0.h"

class classEFC_SYS_COMMON;

class classEFC11 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mAlpha_type;     // +0x12
    unsigned char mClut_no;        // +0x13
    void * mpTex_handle;           // +0x14
    unsigned int * mpEfd;          // +0x18
    unsigned int * mpSeq;          // +0x1c
    unsigned int mRgba;            // +0x20, mR mG mB mA as one word
    unsigned int mRadius_angle;    // +0x24, mRadius (low) and mAngle (high)
    short mZ_ofs;                  // +0x28
    unsigned char mFrame;          // +0x2a
    unsigned char mSet_no;         // +0x2b
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x48 - 0x2d];
    unsigned int mDir;             // +0x48, mDir_x and mDir_y as one word
    unsigned char _pad_4c[0x4e - 0x4c];
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
};

extern int DAT_004e7490 __attribute__((section(".data")));
// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

extern "C" classEFC11 * call(classEFC_SYS_COMMON *, unsigned long);
extern "C" unsigned int Calc_vector_direction(float *);

// Shared pseudo-random seed. Accessing it by name (not through a
// constant address) lets MWCC schedule the stack stores around it.
extern unsigned int DAT_004ec270;
// The seed is stepped in place as one
// assignment expression.
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned int Set_powder_mark(float * pos, float * norm)
{
    classEFC11 * pEfc;
    sceVu0FVECTOR ofs;
    float * pFrnd = DAT_004272f0;

    if ((pEfc = call((classEFC_SYS_COMMON *)&DAT_004e7490, 0x2110002)) != 0) {
        ofs[0] = 10.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
        ofs[1] = 0.0f;
        ofs[2] = 10.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
        ofs[3] = 1.0f;
        sceVu0AddVector(pEfc->mPos, pos, ofs);
        pEfc->mDir = Calc_vector_direction(norm);
        pEfc->mStatus |= 0x47;
        pEfc->mRgba = 0xa0ffffff;
        pEfc->mClut_no = 0;
        pEfc->mRadius_angle = (RAND_STEP() & 0x0fff003f) + 0x600;
        pEfc->mRno0 = 0;
        pEfc->mAlpha_type = 1;
        pEfc->mEntry_type = 2;
        pEfc->mpSeq = pEfc->mpEfd + pEfc->mpEfd[7 + (RAND_STEP() & 1)];
        pEfc->mFrame = ((unsigned char *)pEfc->mpSeq)[2];
        pEfc->mZ_ofs = -10;
        sceVu0CopyVector(pEfc->mPos_old, pEfc->mPos);
        return 1;
    }
    return 0;
}

#endif
