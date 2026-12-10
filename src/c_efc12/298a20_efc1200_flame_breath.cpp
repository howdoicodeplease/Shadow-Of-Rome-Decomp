// Recovered from c_efc12.cpp: efc1200_flame_breath at 0x298a20, 868 bytes.
// big10 clean C

#ifndef RECOVERED_EFC1200_FLAME_BREATH_CPP
#define RECOVERED_EFC1200_FLAME_BREATH_CPP

#include "include/vu0.h"

class classEFC_PCKT_SYS;
class classEFFECT;
struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m07;              // +0x07
    unsigned int m08;               // +0x08
    unsigned char _pad_c[4];
    unsigned char m10;              // +0x10
    unsigned char m11;              // +0x11
    unsigned char m12;              // +0x12
    unsigned char _pad_13;
    unsigned int *m14;              // +0x14
    unsigned int m18;               // +0x18
    unsigned int m1c;               // +0x1c
    sceVu0FVECTOR m20;              // +0x20
    sceVu0FVECTOR m30;              // +0x30
};

struct EFC12_OYA {
    unsigned char mFlag;            // +0x000
    unsigned char _pad_1[0xe0 - 1];
    sceVu0FMATRIX *mpMat;           // +0x0e0
    unsigned char _pad_e4[0x320 - 0xe4];
    unsigned int mParts_flag;       // +0x320
};

class classEFC12 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    unsigned int *mpEfd;            // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;             // +0x20
    unsigned short mAng;            // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0xb];
    classEFC_PCKT_SYS *mpData;      // +0x38
    unsigned char _pad_3c[4];
    EFC12_OYA *mpOya;               // +0x40
    unsigned char _pad_44[0x4c];
    sceVu0FVECTOR mOfs;             // +0x90
    unsigned char mJnt;             // +0xa0
    unsigned char mEnd;             // +0xa1
    unsigned char mBit;             // +0xa2

    void efc1200_flame_breath(void);
};

extern float DAT_004272f0[];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON *call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
unsigned int efc1200_pckt_move(EFC_PCKT_HEAD *pHead);

#define RAND() (*(unsigned int *)0x4ec270 = \
    ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR0 ((float *)0x70000000)
#define SPR1 ((float *)0x70000010)

void classEFC12::efc1200_flame_breath(void)
{
    EFC_PCKT_POLYGON *pPckt;

    if (!mEnd) {
        if ((mpOya->mFlag & 0x18) || (mpOya->mParts_flag & (1 << (mBit + 4)))) {
            mEnd = 1;
        }
    }
    switch (mRno2) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 64, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno2 = 1;
    case 1:
        if (mEnd) {
            mRno2 = 2;
            break;
        }
        if (!(mpOya->mParts_flag & (1 << mBit))) {
            break;
        }
        if ((pPckt = call(mpData)) != 0) {
            pPckt->m07 = 4;
            pPckt->m12 = 0;
            pPckt->m18 = mRgba;
            pPckt->m1c = mAng + (RAND() & 0xfff0000);
            pPckt->m10 = 1;
            pPckt->m14 = mpEfd + mpEfd[2];
            pPckt->m11 = ((unsigned char *)pPckt->m14)[2];
            SPR0[0] = 0.0f;
            SPR0[1] = 0.0f;
            SPR0[2] = 4.0f + DAT_004272f0[RAND() & 0x3f];
            *(int *)0x7000000c = 0;
            sceVu0ApplyMatrix(pPckt->m30, mpOya->mpMat[mJnt], SPR0);
            sceVu0ApplyMatrix(SPR0, mpOya->mpMat[mJnt], mOfs);
            SPR1[0] = 10.0f * DAT_004272f0[RAND() & 0x3f];
            SPR1[1] = 10.0f * DAT_004272f0[RAND() & 0x3f];
            SPR1[2] = 10.0f * DAT_004272f0[RAND() & 0x3f];
            *(int *)0x7000001c = 0;
            sceVu0AddVector(pPckt->m20, SPR0, SPR1);
        }
        break;
    case 2:
        break;
    }
    if (!move(mpData, (void *)efc1200_pckt_move) && mEnd) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
