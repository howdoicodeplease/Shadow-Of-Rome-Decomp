// Recovered from c_efc1b.cpp: efc1b02_move at 0x31ea20, 936 bytes.
// tooling clean C

#ifndef RECOVERED_EFC1B02_MOVE_CPP
#define RECOVERED_EFC1B02_MOVE_CPP

// classEFC1B::efc1b02_move (0x31ea20): follows the parent until it ends,
// grows the square to its full size, then fades it out; every frame it
// rebuilds the four corner vertices from the size, angles and position.

#include "include/vu0.h"

class classHEAP;

struct EFC1B_PARENT {
    unsigned char m0;
    unsigned char _pad_1[0x1f];
    unsigned long m20;
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR m90;
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12;
    unsigned char mKind;            // +0x13
    unsigned char _pad_14[0xf];
    unsigned char mAlpha;           // +0x23
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0xb];
    sceVu0FVECTOR *mpFv;            // +0x38
    unsigned char _pad_3c[4];
    EFC1B_PARENT *mpParent;         // +0x40
    unsigned char _pad_44[4];
    short mAng[4];                  // +0x48
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x40];
    unsigned char mEnd;             // +0xa0
    unsigned char _pad_a1[3];
    unsigned short mSize_max;       // +0xa4
    unsigned short mTimer;          // +0xa6
    unsigned char _pad_a8[8];
    unsigned int mGrow;             // +0xb0

    void efc1b02_move();
};

extern classHEAP DAT_004bd6c0;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
void Vu0_make_matrix_YXZ(float (*)[4], short *);

#define SPR_VTX ((sceVu0FVECTOR *)0x70000000)
#define SPR_MAT ((float (*)[4])0x70000200)
#define SPR_F0 (*(float *)0x700002e0)
#define SPR_F1 (*(float *)0x700002e4)
#define SPR_I (*(int *)0x700002e0)

void classEFC1B::efc1b02_move()
{
    sceVu0FVECTOR *pFv;

    if (!mEnd) {
        if (mKind > 2) {
            if ((mpParent->m0 & 0x18) || --mTimer == 0)
                mEnd = 1;
        } else if ((mpParent->m0 & 0x18) || !(mpParent->m20 & 0xc0000000000UL)) {
            mEnd = 1;
        } else {
            sceVu0CopyVector(mPos, mpParent->m90);
        }
    }
    switch (mRno2) {
    case 0:
        if ((mpFv = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 64, 16)) == 0) {
            mStatus |= 0x8000;
            return;
        }
        mRno2++;
    case 1:
        if (mEnd) {
            mRno2 = 2;
            break;
        }
        mSize += mSize_max / mGrow;
        if (mSize > mSize_max)
            mSize = mSize_max;
        break;
    case 2:
        if (mAlpha < 13) {
            mStatus |= 0x8000;
            return;
        }
        mAlpha -= 12;
        break;
    }
    SPR_F0 = 0.0883875f * Vu0IntToFloat(mSize);
    SPR_F1 = -SPR_F0;
    Vu0SetVectorXYZ1(SPR_VTX[0], SPR_F1, SPR_F1, 0.0f);
    Vu0SetVectorXYZ1(SPR_VTX[1], SPR_F0, SPR_F1, 0.0f);
    Vu0SetVectorXYZ1(SPR_VTX[2], SPR_F1, SPR_F0, 0.0f);
    Vu0SetVectorXYZ1(SPR_VTX[3], SPR_F0, SPR_F0, 0.0f);
    SPR_VTX[0][3] = SPR_VTX[1][3] = SPR_VTX[2][3] = SPR_VTX[3][3] = 1.0f;
    Vu0_make_matrix_YXZ(SPR_MAT, mAng);
    sceVu0CopyVector(SPR_MAT[3], mPos);
    pFv = mpFv;
    for (SPR_I = 4; SPR_I--;) {
        sceVu0ApplyMatrix(pFv[SPR_I], SPR_MAT, *(sceVu0FVECTOR *)(0x70000000 + SPR_I * 16));
    }
}

#endif
