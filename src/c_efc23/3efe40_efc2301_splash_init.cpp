// Recovered from c_efc23.cpp: efc2301_splash_init at 0x3efe40, 668 bytes.

#ifndef RECOVERED_EFC2301_SPLASH_INIT_CPP
#define RECOVERED_EFC2301_SPLASH_INIT_CPP

// Recovered from c_efc23.cpp: classEFC23::efc2301_splash_init at 0x3efe40, 668 bytes.
// Sets up a water splash: random size with the given radius, the animation
// entry for the sequence, which side it faces (kind 0 or 1), its life, gravity,
// position and speed. The draw mode depends on the stage flags. After setting
// the colour (swapping red and green for the low-violence colours) it darkens
// the colour by how covered from light the position is, and alternates a flip
// flag between splashes.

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

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[4];
    int *mpAnm_tbl;                 // +0x18
    int *mpAnm;                     // +0x1c
    unsigned char mCol[4];          // +0x20
    unsigned int mSize;             // +0x24
    short mAnm_cnt;                 // +0x28
    unsigned char mAnm_num;         // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0x21];
    unsigned char mTrans;           // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mOld_pos;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    unsigned char _pad_80[0x10];
    float mGrav;                    // +0x90
    int mBlend0;                    // +0x94
    int mBlend1;                    // +0x98
    short mTimer;                   // +0x9c
    unsigned char mKind;            // +0x9e
    unsigned char mFlip;            // +0x9f

    void efc2301_splash_init(float *Pos, float *Spd, float grav, unsigned short radius, unsigned char kind, unsigned char seq);
};

#define SPR_RATE (*(float *)0x700002e0)

extern int DAT_004ec270;
extern unsigned int DAT_004e483c;
extern unsigned char DAT_00551403;
extern unsigned int DAT_004b202c __attribute__((section(".sdata")));
extern classEFC_COLOR DAT_00568f50;
extern classLIGHT DAT_00503b80;

static inline unsigned char efc23_col_rate(unsigned char col)
{
    return (int)(SPR_RATE * Vu0IntToFloat(col));
}

void classEFC23::efc2301_splash_init(float *Pos, float *Spd, float grav, unsigned short radius, unsigned char kind, unsigned char seq)
{
    unsigned char tmp;

    mStatus |= 0x40;
    *(unsigned int *)mCol = 0x70000023;
    mRno1 = 0;
    mSize = ((DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xfff0000)
          | radius;
    mRno2 = 0;
    mRno0 = 1;
    mTrans = 2;
    mAnm_cnt = 0;
    mpAnm = mpAnm_tbl + mpAnm_tbl[seq + 2];
    mAnm_num = ((unsigned char *)mpAnm)[2];
    switch (kind) {
    case 0:
        mKind = 0;
        break;
    case 1:
        mKind = 1;
        break;
    }
    mTimer = 60;
    mGrav = grav;
    sceVu0CopyVector(mPos, Pos);
    sceVu0CopyVector(mOld_pos, mPos);
    sceVu0CopyVector(mSpd, Spd);
    if (DAT_004e483c & 0x20) {
        mBlend0 = 7;
        mBlend1 = 5;
    } else if (DAT_004e483c & 0x40) {
        mBlend0 = 7;
        mBlend1 = 2;
    } else if (DAT_004e483c & 0x100) {
        mBlend0 = 6;
        mBlend1 = 0;
    } else {
        mBlend0 = 2;
        mBlend1 = 2;
    }
    DAT_00568f50.efc_col_set((classEFFECT *)this, 4, 0);
    if (DAT_00551403 & 0x20) {
        tmp = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = tmp;
    }
    SPR_RATE = DAT_00503b80.get_cover_rate(mPos);
    mCol[0] = (int)(SPR_RATE * Vu0IntToFloat(mCol[0]));
    mCol[1] = (int)(SPR_RATE * Vu0IntToFloat(mCol[1]));
    mCol[2] = (int)(SPR_RATE * Vu0IntToFloat(mCol[2]));
    mFlip = DAT_004b202c & 1;
    DAT_004b202c++;
}

#endif
