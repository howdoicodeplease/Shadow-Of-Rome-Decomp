// Recovered from c_efc18.cpp: efc1802_blood_pline at 0x2f5510, 976 bytes.

#ifndef RECOVERED_EFC1802_BLOOD_PLINE_CPP
#define RECOVERED_EFC1802_BLOOD_PLINE_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1802_blood_pline at 0x2f5510, 976 bytes.
// Blood polyline. Mode 0 allocates the vertices, mode 1 fades the alpha and
// steps the texture pattern down as the alpha falls, mode 2 spawns the blood
// stain on the ground and ends. Each frame then runs speed-scaled motion steps.

#include "include/vu0.h"

class classEFC_SYS_COMMON;
class classEFFECT;

class classEFC18 {
public:
    unsigned char _pad_0[4];
    unsigned int mId;               // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    int *mpPat_tbl;                 // +0x18
    unsigned char *mpPat;           // +0x1c
    unsigned char _pad_20[3];
    unsigned char mAlpha8;          // +0x23
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[4];
    unsigned char mPat_no;          // +0x2a
    unsigned char _pad_2b[1];
    unsigned char mMode;            // +0x2c
    unsigned char _pad_2d[11];
    unsigned char *mpPckt;          // +0x38
    unsigned char _pad_3c[20];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    sceVu0FVECTOR mAcc;             // +0x80
    unsigned int mTimer;            // +0x90
    unsigned int mAlpha;            // +0x94
    unsigned int mSize_fix;         // +0x98
    unsigned int mStep;             // +0x9c

    void efc1802_blood_pline(void);
};

extern int DAT_004e7490 __attribute__((section(".data")));
extern float DAT_004e4834;

extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" classEFC18 * call(classEFC_SYS_COMMON *, unsigned long);
extern "C" void efc1801_blood_earth_init(classEFC18 *, classEFC18 *);
extern "C" void vertex_move(classEFFECT *, unsigned int);

static inline int efc_speed(int n)
{
    float s = DAT_004e4834; float f = Vu0IntToFloat(n); return (int)(f * s);
}

void classEFC18::efc1802_blood_pline(void)
{
    classEFC18 *pEfc_child;
    unsigned int sub;
    unsigned int i;

    sub = efc_speed(256);
    switch (mMode) {
    case 0:
        if (!vertex_malloc((classEFFECT *)this, 0x7f1c03)) {
            mStatus |= 0x8000;
            return;
        }
        mMode = 1;
        mStep = 0;
        mTimer = 0;
        mStep = 0;
    case 1:
        mTimer++;
        mSize_fix += efc_speed(18432);
        if (sub < mAlpha) {
            mAlpha -= sub;
        } else {
            mMode = 2;
        }
        mAlpha8 = mAlpha >> 8;
        if (mStep == 2 && mAlpha8 < (mAlpha >> 2)) {
            mpPat = (unsigned char *)&mpPat_tbl[mpPat_tbl[5]];
            mPat_no = mpPat[2];
            mStep = 3;
        } else if (mStep == 1 && mAlpha8 < mAlpha / 3) {
            mpPat = (unsigned char *)&mpPat_tbl[mpPat_tbl[4]];
            mPat_no = mpPat[2];
            mStep = 2;
        } else if (mStep == 0 && mAlpha8 < (mAlpha >> 1)) {
            mpPat = (unsigned char *)&mpPat_tbl[mpPat_tbl[3]];
            mPat_no = mpPat[2];
            mStep = 1;
        }
        mpPckt[1] = mAlpha8;
        break;
    case 2:
        if ((pEfc_child = call((classEFC_SYS_COMMON *)&DAT_004e7490, (((unsigned long)mId & 0xffffffffUL) << 32) | 0x1180001)) != 0) {
            efc1801_blood_earth_init(pEfc_child, this);
        }
        mStatus |= 0x8000;
        break;
    }
    mSize = mSize_fix >> 8;
    mAlpha8 = mAlpha >> 8;
    if (!(mStatus & 0x8000)) {
        { float s = DAT_004e4834; i = (int)(s * 4.0f); }
        while (i != 0) {
            mStep++;
            if (*(float *)&mTimer * mSpd[2] < 0.0f) {
                mSpd[2] = mSpd[2] - mAcc[2];
            }
            sceVu0ScaleVector(mAcc, mAcc, 0.98f);
            if (mStep == 0) {
                vertex_move((classEFFECT *)this, 1);
            } else {
                vertex_move((classEFFECT *)this, 1);
            }
            Vu0CopyVectorMove(mPos_old, mPos);
            Vu0AddVector(mPos, mPos, mSpd);
            Vu0AddVector(mSpd, mSpd, mAcc);
            i--;
        }
    }
}

#endif
