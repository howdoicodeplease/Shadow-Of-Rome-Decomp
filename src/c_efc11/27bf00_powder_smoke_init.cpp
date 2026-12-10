// Recovered from c_efc11.cpp: powder_smoke_init at 0x27bf00, 416 bytes.
// powder smoke init; Vu0SetVectorXYZ1

#ifndef RECOVERED_POWDER_SMOKE_INIT_CPP
#define RECOVERED_POWDER_SMOKE_INIT_CPP

// Recovered from c_efc11.cpp: classEFC11::powder_smoke_init at 0x27bf00,
// 416 bytes. Sets up one powder smoke puff: translucent white, a random
// angle, one of two animation sequences picked at random, a small random
// upward speed from the frnd table, and a random spin direction.

#include "include/vu0.h"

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
    unsigned char _pad_28[2];
    unsigned char mFrame;          // +0x2a
    unsigned char mSet_no;         // +0x2b
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x4e - 0x2d];
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    sceVu0FVECTOR mSpd;            // +0x70
    sceVu0FVECTOR mAdd;            // +0x80
    int mDir;                      // +0x90
    void powder_smoke_init(void);
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

// Shared pseudo-random seed at 0x4ec270, stepped in place. Written as one
// expression: the retail code reads the seed once in the first three uses
// and twice in the last.
#define EFC_RAND() (*(unsigned int *)0x4ec270 = \
    ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC11::powder_smoke_init(void)
{
    float * pFrnd = DAT_004272f0;

    mStatus |= 0x3f;
    mRgba = 0xa0ffffff;
    mClut_no = 0;
    mRadius_angle = (EFC_RAND() & 0x0fff0000) + 128;
    mRno0 = 0;
    mAlpha_type = 1;
    mEntry_type = 1;
    mpSeq = mpEfd + mpEfd[7 + (EFC_RAND() & 1)];
    mFrame = ((unsigned char *)mpSeq)[2];
    Vu0SetVectorXYZ1(mSpd, 0.0f, 0.3f * pFrnd[EFC_RAND() & 0x3f], 0.0f);
    sceVu0CopyVector(mPos_old, mPos);
    mDir = (EFC_RAND() & 1) ? 2 : -2;
}

#endif
