// Recovered from c_efc18.cpp: efc1806_blood_stick_init at 0x2f3d40, 540 bytes.

#ifndef RECOVERED_EFC1806_BLOOD_STICK_INIT_CPP
#define RECOVERED_EFC1806_BLOOD_STICK_INIT_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1806_blood_stick_init at 0x2f3d40, 540 bytes.
// Sets up a blood splat stuck to a surface: colour, random size around the
// given radius, one of two animation patterns, and the surface direction
// from its normal, placed at pos. The colour comes from the colour table
// (red and green swapped when the low-violence flag is set) and is darkened
// by how much the spot is shadowed.

#include "include/vu0.h"

class classEFFECT;

class classEFC_COLOR {
public:
    void efc_col_set(classEFFECT *pEfc, unsigned int no, unsigned int flag);
};

class classLIGHT {
public:
    float get_cover_rate(float *pos);
};

struct EFC_ANIM_HEAD {
    int pad0[3];
    int mTop[2];
};

struct EFC_SPR_WORK {
    unsigned char _pad_0[0x2e0];
    float mCover_rate;              // +0x2e0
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
    unsigned int mSize;             // +0x24
    short mSpd;                     // +0x28
    unsigned char mAnim_cnt;        // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0x1b];
    unsigned int mDirection;        // +0x48
    unsigned short mSize_y;         // +0x4c
    unsigned char mType;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x24];
    unsigned int mAlpha;            // +0x94

    void efc1806_blood_stick_init(float * pos, float * norm, unsigned short radius);
};

extern classEFC_COLOR DAT_00568f50;
extern classLIGHT DAT_00503b80;
extern int DAT_004ec274;
extern unsigned char DAT_00551403;
unsigned int Calc_vector_direction(float *);

#define SPR ((EFC_SPR_WORK *)0x70000000)
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + ((unsigned int)DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5)

void classEFC18::efc1806_blood_stick_init(float * pos, float * norm, unsigned short radius)
{
    unsigned char tmp;

    mStatus |= 0x259;
    *(unsigned int *)mCol = 0x6f010640;
    mRno1 = 0;
    mSize = (RAND_STEP() & 0xfff0000) | radius;
    mRno2 = 0;
    mRno0 = 1;
    mType = 2;
    mSpd = -10;
    mpAnim_data = (unsigned char *)((int *)mpAnim + mpAnim->mTop[RAND_STEP() & 1]);
    mAnim_cnt = mpAnim_data[2];
    mAlpha = mCol[3] << 8;
    mDirection = Calc_vector_direction(norm);
    mSize_y = ((unsigned short *)&mSize)[1];
    sceVu0CopyVector(mPos, pos);
    sceVu0CopyVector(mPos_old, mPos);
    DAT_00568f50.efc_col_set((classEFFECT *)this, 4, 0);
    if (DAT_00551403 & 0x20) {
        tmp = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = tmp;
    }
    SPR->mCover_rate = DAT_00503b80.get_cover_rate(mPos);
    mCol[0] = (int)(SPR->mCover_rate * Vu0IntToFloat(mCol[0]));
    mCol[1] = (int)(SPR->mCover_rate * Vu0IntToFloat(mCol[1]));
    mCol[2] = (int)(SPR->mCover_rate * Vu0IntToFloat(mCol[2]));
}

#endif
