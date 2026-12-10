// Recovered from c_efc18.cpp: efc1803_blood_neck_init at 0x2f4bf0, 492 bytes.

#ifndef RECOVERED_EFC1803_BLOOD_NECK_INIT_CPP
#define RECOVERED_EFC1803_BLOOD_NECK_INIT_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1803_blood_neck_init at 0x2f4bf0, 492 bytes.
// Sets up a neck-cut blood spurt: colour, random size, life and flags, the
// offset (origin when none), the start position at the parent joint (or the
// offset), and its colour entry (swapping red and green when the low-violence
// colour flag is set). Unless blood effects are restricted or the type is 7,
// it also spawns the shared blood effect 89 there; type 1 then switches to
// joint 6.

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
    unsigned char _pad_ba;
    unsigned char mBlood_flag;      // +0xbb

    void efc1803_blood_neck_init(float *offset, unsigned int timer, unsigned int flag);
};

extern EFC18_JNT_SIZE DAT_004664b6[];
extern classEFC_COLOR DAT_00568f50;
extern int DAT_004ec274;
extern unsigned char DAT_00551403;

void Set_all_tbl_efc_pos(unsigned short no, unsigned int attr, float *pos);

void classEFC18::efc1803_blood_neck_init(float *offset, unsigned int timer, unsigned int flag)
{
    unsigned char tmp;
    unsigned char type;
    float *pFrnd;

    mStatus |= 0x219;
    *(unsigned int *)mCol = 0x6f010640;
    mRno1 = 0;
    mSize = ((DAT_004ec274 = ((DAT_004ec274 << 1) + ((unsigned int)DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5) & 0xfff0000)
          + DAT_004664b6[(flag >> 6) & 0x3f].mSize;
    mRno2 = 0;
    mRno0 = 1;
    mSpd = -10;
    mTimer = timer << 8;
    mFlag = flag;
    mScale = 512;
    mBlood_flag = 1;
    type = (mFlag >> 6) & 0x3f;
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
    if (!(DAT_00551403 & 0x40) && type != 7) {
        Set_all_tbl_efc_pos(89, 0x4000, mPos);
        if (type == 1) {
            mFlag &= ~0xfc0;
            mFlag |= 0x180;
        }
    }
}

#endif
