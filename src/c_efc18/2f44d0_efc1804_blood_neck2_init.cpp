// Recovered from c_efc18.cpp: efc1804_blood_neck2_init at 0x2f44d0, 396 bytes.

// Recovered from c_efc18.cpp: classEFC18::efc1804_blood_neck2_init at 0x2f44d0, 396 bytes.
// Starts the neck blood spray: sets its colour, a random size high half plus
// the size for joint (flag >> 6) & 63, its timer and flags, and its offset
// (or the origin). It then places itself at that joint of its parent model,
// or at the offset when it has none, and applies its two colour tables (with
// red and green swapped in the alternate blood colour mode).

#ifndef RECOVERED_EFC1804_BLOOD_NECK2_INIT_CPP
#define RECOVERED_EFC1804_BLOOD_NECK2_INIT_CPP

#include "include/vu0.h"

class classEFFECT;

class classEFC_COLOR {
public:
    void efc_col_set(classEFFECT *pEfc, unsigned int no, unsigned int flag);
};

struct EFC18_JNT_SIZE {
    unsigned short mSize;
    unsigned char _pad_2[30];
};

struct EFC18_PARENT {
    unsigned char _pad_0[0xe0];
    sceVu0FMATRIX *mpJnt_mat;       // +0xe0
};

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[0xc];
    unsigned char mCol[4];          // +0x20
    unsigned int mSize;             // +0x24
    short mSpd;                     // +0x28
    unsigned char _pad_2a[2];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0x13];
    EFC18_PARENT *mpParent;         // +0x40
    unsigned char _pad_44[0xc];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x30];
    unsigned int mTimer;            // +0x90
    unsigned char _pad_94[0xc];
    sceVu0FVECTOR mOffset;          // +0xa0
    unsigned int mFlag;             // +0xb0
    unsigned char _pad_b4[4];
    short mScale;                   // +0xb8

    void efc1804_blood_neck2_init(float *offset, unsigned int timer, unsigned int flag);
};

extern EFC18_JNT_SIZE DAT_004664ba[];
extern classEFC_COLOR DAT_00568f50;
extern int DAT_004ec274;
extern unsigned char DAT_00551403;

void classEFC18::efc1804_blood_neck2_init(float *offset, unsigned int timer, unsigned int flag)
{
    unsigned char tmp;
    float *pFrnd;

    mStatus |= 0x219;
    *(unsigned int *)mCol = 0x6f01083b;
    mRno1 = 0;
    mSize = ((DAT_004ec274 = ((DAT_004ec274 << 1) + ((unsigned int)DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5) & 0xfff0000)
          + DAT_004664ba[(flag >> 6) & 0x3f].mSize;
    mRno2 = 0;
    mRno0 = 1;
    mSpd = -10;
    mTimer = timer << 8;
    mFlag = flag;
    mScale = 768;
    if (offset != 0) {
        sceVu0CopyVector(mOffset, offset);
    } else {
        mOffset[0] = mOffset[1] = mOffset[2] = 0.0f;
        mOffset[3] = 1.0f;
    }
    if (mpParent != 0) {
        pFrnd = mpParent->mpJnt_mat[mFlag & 0x3f][3];
        sceVu0CopyVector(mPos, pFrnd);
    } else {
        sceVu0CopyVector(mPos, mOffset);
    }
    DAT_00568f50.efc_col_set((classEFFECT *)this, 0x2000000, 0);
    if (DAT_00551403 & 0x20) {
        tmp = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = tmp;
    }
    DAT_00568f50.efc_col_set((classEFFECT *)this, 0x2000001, 0);
}

#endif
