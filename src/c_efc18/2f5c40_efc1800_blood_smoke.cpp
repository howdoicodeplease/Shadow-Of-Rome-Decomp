// Recovered from c_efc18.cpp: efc1800_blood_smoke at 0x2f5c40, 564 bytes.

#ifndef RECOVERED_EFC1800_BLOOD_SMOKE_CPP
#define RECOVERED_EFC1800_BLOOD_SMOKE_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1800_blood_smoke at 0x2f5c40, 564 bytes.
// Blood smoke puff. Phase 1 grows the puff and counts down its first wait,
// then picks a random second wait of 1 to 16 frames. Phase 2 counts that
// down. Phase 3 fades the alpha out and flags the effect finished once it is
// gone. All timers run in 1/256 frames scaled by the game speed. Each frame
// then runs four speed-scaled steps of motion, with velocity and
// acceleration both damped by 0.99 per step.

#include "include/vu0.h"

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x11];
    unsigned char mAlpha8;          // +0x23
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[6];
    unsigned char mMode;            // +0x2c
    unsigned char _pad_2d[0x23];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    sceVu0FVECTOR mAcc;             // +0x80
    unsigned int mTimer;            // +0x90
    unsigned int mAlpha;            // +0x94
    unsigned int mSize_fix;         // +0x98

    void efc1800_blood_smoke(void);
};

extern float DAT_004e4834;
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

static inline int efc_speed(int n)
{
    float s = DAT_004e4834; float f = Vu0IntToFloat(n); return (int)(f * s);
}

void classEFC18::efc1800_blood_smoke(void)
{
    unsigned int sub;
    unsigned int i;

    sub = efc_speed(256);
    switch (mMode) {
    case 0:
        mMode = 1;
    case 1:
        mSize_fix += efc_speed(2048);
        mSize = mSize_fix >> 8;
        if (mTimer <= sub) {
            mTimer = ((RAND_STEP() & 0xf) + 1) << 8;
            mMode = 2;
        } else {
            mTimer -= sub;
        }
        break;
    case 2:
        if (mTimer <= sub) {
            mMode = 3;
        } else {
            mTimer -= sub;
        }
        break;
    case 3:
        if (mAlpha <= sub) {
            mStatus |= 0x8000;
        } else {
            mAlpha -= sub;
            mAlpha8 = mAlpha >> 8;
        }
        break;
    }
    { float s = DAT_004e4834; i = (int)(s * 4.0f); }
    while (i != 0) {
        Vu0AddVector(mPos, mPos, mSpd);
        Vu0AddVector(mSpd, mSpd, mAcc);
        sceVu0ScaleVector(mSpd, mSpd, 0.99f);
        sceVu0ScaleVector(mAcc, mAcc, 0.99f);
        i--;
    }
}

#endif
