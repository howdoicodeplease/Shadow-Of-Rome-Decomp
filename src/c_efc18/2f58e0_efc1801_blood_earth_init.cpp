// Recovered from c_efc18.cpp: efc1801_blood_earth_init at 0x2f58e0, 528 bytes.

#ifndef RECOVERED_EFC1801_BLOOD_EARTH_INIT_CPP
#define RECOVERED_EFC1801_BLOOD_EARTH_INIT_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1801_blood_earth_init at 0x2f58e0, 528 bytes.
// Sets up a blood pool on the ground below the parent: colour with a random
// alpha, random size and spread, one of two animation patterns, then starts
// 10 units above the parent and drops onto the floor. Without a floor the
// effect ends at once. A random life of 1 or 2 is set, and red and green swap
// when the low-violence colour flag is set.

#include "include/vu0.h"

class classADJ_SCR_LINE {
public:
    void init(void *pMan, void *pWork);
    int floor_check_pos(float *pos, float *height);
};

struct EFC_ANIM_HEAD {
    int pad0[3];
    int mTop[2];
};

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[4];
    EFC_ANIM_HEAD *mpAnim;          // +0x18
    unsigned char *mpAnim_data;     // +0x1c
    unsigned char mCol[4];          // +0x20
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[2];
    short mSpd;                     // +0x28
    unsigned char mAnim_cnt;        // +0x2a
    unsigned char _pad_2b[0x23];
    unsigned char mType;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x20];
    unsigned int mTimer;            // +0x90
    unsigned int mAlpha;            // +0x94
    unsigned int mSize_fix;         // +0x98

    void efc1801_blood_earth_init(classEFC18 * pOya);
};

extern classADJ_SCR_LINE DAT_004bd8c0;
extern unsigned char DAT_004c8ad0[];
extern int DAT_004ec270;
extern unsigned char DAT_00551403;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void classEFC18::efc1801_blood_earth_init(classEFC18 * pOya)
{
    float height;
    unsigned char tmp;

    mRno0 = 1;
    mType = 2;
    mStatus |= 0x207;
    *(unsigned int *)mCol = 0x18000040;
    mCol[3] += RAND_STEP() & 0x3f;
    mAlpha = mCol[3] << 8;
    mRno1 = 0;
    mSpd = -10;
    mSize = (RAND_STEP() & 0x3f) + 384;
    mSize_fix = mSize << 8;
    mpAnim_data = (unsigned char *)((int *)mpAnim + mpAnim->mTop[RAND_STEP() & 1]);
    mAnim_cnt = mpAnim_data[2];
    sceVu0CopyVector(mPos, pOya->mPos);
    mPos[1] += 10.0f;
    DAT_004bd8c0.init(DAT_004c8ad0, 0);
    if (!DAT_004bd8c0.floor_check_pos(mPos, &height)) {
        mStatus |= 0x8000;
        return;
    }
    mPos[1] = height;
    sceVu0CopyVector(mPos_old, mPos);
    mTimer = (RAND_STEP() & 1) + 1;
    if (DAT_00551403 & 0x20) {
        tmp = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = tmp;
    }
}

#endif
