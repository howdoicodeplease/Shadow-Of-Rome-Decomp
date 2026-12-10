// Recovered from c_audience.cpp: Audience200 at 0x1fabd0, 364 bytes.
// kill loop inlined twice

// Audience200 at 0x1fabd0, 364 bytes.

#ifndef RECOVERED_AUDIENCE200_CPP
#define RECOVERED_AUDIENCE200_CPP

#include "include/vu0.h"

struct AUDIENCE_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[2];
    unsigned char mRno0;            // +0x4
    unsigned char mRno1;            // +0x5
    unsigned char mRno2;            // +0x6
    unsigned char mRno3;            // +0x7
    unsigned char mBit;             // +0x8
    unsigned char _pad_9[2];
    unsigned char mAttr;            // +0xb
    unsigned char _pad_c[2];
    short mTimer;                   // +0xe
    unsigned char _pad_10[2];
    short mTime;                    // +0x12
    unsigned char _pad_14[4];
    unsigned int mSe;               // +0x18
    unsigned char _pad_1c[4];
    unsigned int mSe_vol;           // +0x20
    unsigned int mSe_attr;          // +0x24
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long mSe_flag;         // +0x30
    unsigned char _pad_38[8];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x60 - 0x50];
};

extern unsigned long DAT_004fe920;
extern AUDIENCE_WORK DAT_004fe930[32];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int Audience200(AUDIENCE_WORK *pAd)
{
    float *pPos;

    if (pAd->mAttr & 2) pPos = 0;
    else pPos = pAd->mPos;
    switch (pAd->mRno0) {
    case 0:
        pAd->mSe_flag = 1 << pAd->mBit;
        if ((DAT_004fe920 & pAd->mSe_flag) && !(pAd->mAttr & 4)) {
            AUDIENCE_WORK *q;
            int j;
            for (q = DAT_004fe930, j = 0; j < 32; j++, q++) {
                if (q == pAd) {
                    q->mFlag = 0;
                    break;
                }
            }
        } else {
            pAd->mRno0++;
            pAd->mTimer = pAd->mTime >> 4;
            se_call(pAd->mSe, pAd->mSe_vol, pPos, pAd->mSe_attr, 0, 0);
        }
        break;
    case 1:
        if (pAd->mAttr & 1)
            se_call(pAd->mSe, pAd->mSe_vol, pPos, 4, 0, 0);
        if (pAd->mTimer > 0) {
            pAd->mTimer--;
            if (pAd->mTimer == 0) {
                AUDIENCE_WORK *q;
                int j;
                for (q = DAT_004fe930, j = 0; j < 32; j++, q++) {
                    if (q == pAd) {
                        q->mFlag = 0;
                        break;
                    }
                }
            }
        }
        break;
    }
    return 0;
}

#endif
