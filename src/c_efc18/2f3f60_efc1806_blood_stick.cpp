// Recovered from c_efc18.cpp: efc1806_blood_stick at 0x2f3f60, 884 bytes.

#ifndef RECOVERED_EFC1806_BLOOD_STICK_CPP
#define RECOVERED_EFC1806_BLOOD_STICK_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1806_blood_stick at 0x2f3f60.
// Runs a blood spot stuck to a surface. On the first step it allocates a
// four-vertex quad, builds it around the origin from the spot's size, and
// turns and places it at the spot with its direction matrix. It then waits,
// fades out, and ends; the colour's alpha follows mAlpha each frame.

#include "include/vu0.h"

class classEFFECT;
class classHEAP;
class classSCR_BLOOD;

struct EFC_SPR_WORK {
    sceVu0FVECTOR mVert[4];         // +0x000
    unsigned char _pad_40[0x1c0];
    sceVu0FMATRIX mMat;             // +0x200
    unsigned char _pad_240[0xa0];
    union {
        float mSize;
        int mCnt;
    };                              // +0x2e0
    float mNsize;                   // +0x2e4
};

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0xe];
    unsigned char mCol[4] ;         // +0x20 (as bytes from 0x20)
    unsigned short mSize;           // +0x24
    unsigned short mSize_y;         // +0x26
    unsigned char _pad_28[4];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0xb];
    sceVu0FVECTOR *mpVert;          // +0x38
    unsigned char _pad_3c[0xc];
    short mDirection[2];            // +0x48
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x20];
    unsigned int mTimer;            // +0x90
    unsigned int mAlpha;            // +0x94

    void efc1806_blood_stick(void);
};

extern float DAT_004e4834;
extern unsigned int DAT_004e483c;
extern int DAT_004bd6c0;
extern int DAT_0055f960 __attribute__((section(".data")));

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" unsigned char entry(classSCR_BLOOD *, classEFFECT *, unsigned char);

#define SPR ((EFC_SPR_WORK *)0x70000000)

void classEFC18::efc1806_blood_stick(void)
{
    sceVu0FVECTOR *v;
    unsigned int sub;
    float one;

    {
        float scale = DAT_004e4834;
        int k = 0x100;
        float f = Vu0IntToFloat(k); sub = (int)(f * scale);
    }
    Vu0CopyVector(mPos_old, mPos);
    switch (mRno2) {
    case 0:
        if ((mpVert = (sceVu0FVECTOR *)malloc((classHEAP *)&DAT_004bd6c0, 64, 16)) == 0) {
            mStatus |= 0x8000;
            return;
        }
        SPR->mSize = Vu0IntToFloat(mSize) * 0.08838749676942825f;
        SPR->mNsize = -SPR->mSize;
        Vu0SetVectorXYZ1(SPR->mVert[0], SPR->mNsize, SPR->mNsize, 0.0f);
        Vu0SetVectorXYZ1(SPR->mVert[1], SPR->mSize, SPR->mNsize, 0.0f);
        Vu0SetVectorXYZ1(SPR->mVert[2], SPR->mNsize, SPR->mSize, 0.0f);
        Vu0SetVectorXYZ1(SPR->mVert[3], SPR->mSize, SPR->mSize, 0.0f);
        {
            one = 1.0f;
        }
        SPR->mVert[3][3] = one;
        SPR->mVert[2][3] = one;
        SPR->mVert[1][3] = one;
        SPR->mVert[0][3] = one;
        Vu0_make_matrix_YXZ(SPR->mMat, mDirection);
        Vu0CopyVector(SPR->mMat[3], mPos);
        v = mpVert;
        SPR->mCnt = 4;
        while (SPR->mCnt--) {
            __typeof__(SPR->mCnt) _sh24 = SPR->mCnt;
            sceVu0ApplyMatrix(v[SPR->mCnt], (float (*)[4])0x70000200, (float *)(0x70000000 + _sh24 * 16));
        }
        if (DAT_004e483c & 0x20) {
            mDirection[0] += 0x400;
            entry((classSCR_BLOOD *)&DAT_0055f960, (classEFFECT *)this, 0);
            mStatus |= 0x8000;
            break;
        }
        mTimer = 0x3c00;
        mRno2 = 1;
        break;
    case 1:
        if (mTimer < sub) {
            mRno2 = 3;
        } else {
            mTimer -= sub;
        }
        break;
    case 3:
        if (sub < mAlpha) {
            mAlpha -= sub;
        } else {
            mRno2 = 4;
        }
        break;
    case 4:
        mStatus |= 0x8000;
        break;
    }
    mCol[3] = mAlpha >> 8;
}

#endif
