// Recovered from c_efc11.cpp: Set_powder_smoke at 0x27c2b0, 352 bytes.
// Set_powder_smoke: spawn powder smoke effect with random offset

#ifndef RECOVERED_SET_POWDER_SMOKE_CPP
#define RECOVERED_SET_POWDER_SMOKE_CPP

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
extern "C" void powder_smoke_init(classEFC11 *);

// Shared pseudo-random seed. Accessing it by name (not through a
// constant address) lets MWCC schedule the stack stores around it.
extern unsigned int DAT_004ec270;
// The seed is stepped in place as one
// assignment expression.
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned int Set_powder_smoke(float * pos)
{
    classEFC11 * pEfc;
    sceVu0FVECTOR ofs;
    float * pFrnd = DAT_004272f0;

    if ((pEfc = call((classEFC_SYS_COMMON *)&DAT_004e7490, 0x1110002)) != 0) {
        ofs[0] = 20.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
        ofs[1] = 20.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
        ofs[2] = 20.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
        ofs[3] = 1.0f;
        sceVu0AddVector(pEfc->mPos, pos, ofs);
        powder_smoke_init(pEfc);
        return 1;
    }
    return 0;
}

#endif
