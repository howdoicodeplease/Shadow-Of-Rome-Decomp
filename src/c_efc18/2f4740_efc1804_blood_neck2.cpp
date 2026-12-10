// Recovered from c_efc18.cpp: efc1804_blood_neck2 at 0x2f4740, 876 bytes.
// big10 clean C

#ifndef RECOVERED_EFC1804_BLOOD_NECK2_CPP
#define RECOVERED_EFC1804_BLOOD_NECK2_CPP

#include "include/vu0.h"

class classEFC_PCKT_SYS;
class classEFFECT;
struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[8];
    unsigned int m08;               // +0x08
    unsigned char _pad_c[4];
    unsigned char m10;              // +0x10
    unsigned char m11;              // +0x11
    unsigned char m12;              // +0x12
    unsigned char _pad_13;
    unsigned int *m14;              // +0x14
    union {
        unsigned int m18;           // +0x18
        unsigned char m18b[4];
    };
    unsigned int m1c;               // +0x1c
    sceVu0FVECTOR m20;              // +0x20
};

struct EFC18_OYA {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0xe0 - 1];
    sceVu0FMATRIX *mpMat;           // +0xe0
};

struct EFC18_SPIN {
    unsigned char _pad_0[32];
};

class classEFC18 {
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
    EFC18_OYA *mpOya;               // +0x40
    unsigned char _pad_44[0x4c];
    unsigned int mTimer;            // +0x90
    unsigned char _pad_94[0xc];
    sceVu0FVECTOR mOfs;             // +0xa0
    unsigned int mFlag;             // +0xb0
    unsigned char _pad_b4[4];
    unsigned short mWait;           // +0xb8

    void efc1804_blood_neck2(void);
};

extern float DAT_004272f0[];
extern EFC18_SPIN DAT_004664a0[];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON *call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
unsigned int efc1804_pckt_move(EFC_PCKT_HEAD *pHead);

#define RAND() (*(unsigned int *)0x4ec274 = \
    ((*(unsigned int *)0x4ec274 << 1) + (*(unsigned int *)0x4ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR0 ((float *)0x70000000)
#define SPR1 ((float *)0x70000010)

void classEFC18::efc1804_blood_neck2(void)
{
    EFC_PCKT_POLYGON *pPckt;

    if (mpOya->mFlag & 0x18) {
        mStatus |= 0x8000;
        return;
    }
    switch (mRno2) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 32, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno2 = 1;
    case 1:
        if (mTimer <= 256) {
            mTimer = ((RAND() & 0xf) + 1) << 8;
            mRno2 = 2;
            break;
        }
        mTimer -= 256;
        if (mWait <= 256U) {
            mWait = 768;
            if ((pPckt = call(mpData)) != 0) {
                pPckt->m12 = 1;
                pPckt->m18 = mRgba;
                pPckt->m08 = pPckt->m18b[3] << 8;
                pPckt->m1c = mAng + (RAND() & 0xfff0000);
                pPckt->m10 = 1;
                pPckt->m14 = mpEfd + mpEfd[(RAND() & 1) + 7];
                pPckt->m11 = ((unsigned char *)pPckt->m14)[2];
                sceVu0ApplyMatrix(SPR0, mpOya->mpMat[mFlag & 0x3f], mOfs);
                SPR1[0] = DAT_004272f0[RAND() & 0x3f] - 0.5f;
                SPR1[1] = DAT_004272f0[(RAND() >> 6) & 0x3f] - 0.5f;
                SPR1[2] = DAT_004272f0[(RAND() >> 12) & 0x3f] - 0.5f;
                *(int *)0x7000001c = 0;
                sceVu0AddVector(pPckt->m20, SPR0, SPR1);
            }
        } else {
            mWait -= 256;
        }
        break;
    case 2:
        break;
    }
    *(EFC18_SPIN **)0x700002e4 = &DAT_004664a0[(mFlag >> 6) & 0x3f];
    if (!move(mpData, (void *)efc1804_pckt_move) && mRno2 == 2) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
