// Recovered from c_efc05.cpp: efc0502_blood_earth_init at 0x196750, 568 bytes.

#ifndef RECOVERED_EFC0502_BLOOD_EARTH_INIT_CPP
#define RECOVERED_EFC0502_BLOOD_EARTH_INIT_CPP

// Recovered from c_efc05.cpp: classEFC05::efc0502_blood_earth_init at 0x196750, 568 bytes.
// Sets up a blood pool on the ground below the parent: the Efc05 routine, colour
// with a random alpha, random size, one of two animation patterns, then
// starts 5 units above the parent and drops onto the floor, sitting 5 units
// above it. Without a floor the effect ends at once. A random life of 1 or 2
// and a random fade time of 128 to 254 are set.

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

class classEFC05 {
public:
    unsigned char _pad_0[3];
    unsigned char mType0;           // +0x3
    unsigned char _pad_4[0xc];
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
    unsigned char _pad_2b[5];
    void *mpMove;                   // +0x30
    unsigned char _pad_34[0x1a];
    unsigned char mType;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x20];
    unsigned int mTimer;            // +0x90
    unsigned int mAlpha;            // +0x94

    void efc0502_blood_earth_init(classEFC05 * pOya);
};

extern classADJ_SCR_LINE DAT_004bd8c0;
extern unsigned char DAT_004c8a60[];
extern int DAT_004ec270;
extern unsigned char DAT_00198400[]; // Efc05, the family's main routine

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void classEFC05::efc0502_blood_earth_init(classEFC05 * pOya)
{
    float height;

    mpMove = DAT_00198400;
    mType0 = 2;
    mRno0 = 1;
    mType = 2;
    mStatus |= 0x1f;
    *(unsigned int *)mCol = 0x18000040;
    mCol[3] += RAND_STEP() & 0x3f;
    mRno1 = 0;
    mSpd = -10;
    mSize = (RAND_STEP() & 0x3f) + 512;
    mpAnim_data = (unsigned char *)((int *)mpAnim + mpAnim->mTop[RAND_STEP() & 1]);
    mAnim_cnt = mpAnim_data[2];
    sceVu0CopyVector(mPos, pOya->mPos);
    mPos[1] += 5.0f;
    DAT_004bd8c0.init(DAT_004c8a60, 0);
    if (!DAT_004bd8c0.floor_check_pos(mPos, &height)) {
        mStatus |= 0x8000;
        return;
    }
    mPos[1] = 5.0f + height;
    sceVu0CopyVector(mPos_old, mPos);
    mTimer = (RAND_STEP() & 1) + 1;
    mAlpha = ((RAND_STEP() & 0x3f) + 64) << 1;
}

#endif
