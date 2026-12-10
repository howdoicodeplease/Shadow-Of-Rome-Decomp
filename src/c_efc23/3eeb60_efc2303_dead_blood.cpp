// Recovered from c_efc23.cpp: efc2303_dead_blood at 0x3eeb60, 944 bytes.

// Recovered from c_efc23.cpp: classEFC23::efc2303_dead_blood at 0x3eeb60, 944 bytes.

#ifndef RECOVERED_EFC2303_DEAD_BLOOD_CPP
#define RECOVERED_EFC2303_DEAD_BLOOD_CPP

#include "include/vu0.h"

class classEFFECT;
class classHEAP;
class classSCR_BLOOD;
class classSND_ATR;

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;           // +0x23
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    float (*mpFv)[4];               // +0x38
    unsigned char _pad_3c[0x48 - 0x3c];
    short mRot[4];                  // +0x48
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    unsigned int mAlpha_wk;         // +0x90
    unsigned char _pad_94[4];
    unsigned int mSpd;              // +0x98
    unsigned int mSpd_dec;          // +0x9c
    unsigned int mFlag;             // +0xa0
    void efc2303_dead_blood(void);
};

extern classHEAP DAT_004bd6c0;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classSCR_BLOOD DAT_0055f960;
extern unsigned int DAT_004e483c;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" unsigned char entry(classSCR_BLOOD *, classEFFECT *, unsigned char);

#define SPR_V(n)  ((float *)(0x70000000 + (n) * 16))
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_CNT   (*(int *)0x700002e0)
#define SPR_F0    (*(float *)0x700002e0)
#define SPR_F1    (*(float *)0x700002e4)

void classEFC23::efc2303_dead_blood(void)
{
    float (*pFv)[4];
    unsigned char sndatr[16];

    switch (mRno0) {
    case 0:
        if ((mpFv = (float (*)[4])malloc(&DAT_004bd6c0, 64, 16)) == 0) {
            mStatus |= 0x8000;
            break;
        }
        mRno0++;
    case 1:
        if (mSpd > mSpd_dec) {
            mSize = mSize + (unsigned short)(mSpd >> 16);
            mSpd -= mSpd_dec;
                SPR_F0 = 0.0883874968f * Vu0IntToFloat(mSize);
            SPR_F1 = -SPR_F0;
            Vu0SetVectorXYZ1(SPR_V(0), SPR_F1, SPR_F1, 0.0f);
            Vu0SetVectorXYZ1(SPR_V(1), SPR_F0, SPR_F1, 0.0f);
            Vu0SetVectorXYZ1(SPR_V(2), SPR_F1, SPR_F0, 0.0f);
            Vu0SetVectorXYZ1(SPR_V(3), SPR_F0, SPR_F0, 0.0f);
            SPR_V(0)[3] = SPR_V(1)[3] = SPR_V(2)[3] = SPR_V(3)[3] = 1.0f;
            Vu0_make_matrix_YXZ(SPR_ROT, mRot);
            sceVu0CopyVector(SPR_ROT[3], mPos);
            pFv = mpFv;
            SPR_CNT = 4;
            while (SPR_CNT-- != 0) {
                sceVu0ApplyMatrix(pFv[SPR_CNT], SPR_ROT, (float *)(0x70000000 + SPR_CNT * 16));
            }
        } else {
            get_sndatr_id(&DAT_004b1f54, sndatr, mPos, 5.0f);
            if (!(DAT_004e483c & 0x120)) {
                if (sndatr[0] != 6 && sndatr[0] != 5 && !(mFlag & 0x80)) {
                    mRot[0] += 0x400;
                    entry(&DAT_0055f960, (classEFFECT *)this, 1);
                }
            }
            mAlpha_wk = mAlpha;
            mSpd = 60;
            mRno0++;
        }
        break;
    case 2:
        if (--mSpd != 0) {
            mRno0 = 3;
        }
        break;
    case 3:
        if (--mAlpha_wk == 0) {
            mRno0 = 4;
        }
        mAlpha = mAlpha_wk;
        break;
    case 4:
        mStatus |= 0x8000;
        break;
    }
}

#endif
