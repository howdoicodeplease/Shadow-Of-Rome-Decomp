// Recovered from c_efc11.cpp: efc1103_powder_smoke_screen at 0x27b670, 896 bytes.
// efc1103_powder_smoke_screen

#ifndef RECOVERED_EFC1103_POWDER_SMOKE_SCREEN_CPP
#define RECOVERED_EFC1103_POWDER_SMOKE_SCREEN_CPP

// Recovered from efc11.cpp: classEFC11::efc1103_powder_smoke_screen at
// 0x27b670, 896 bytes. A powder smoke screen. The first frame allocates 32
// packets. Then it emits four puffs a frame until the packets run out: each
// takes the effect's colour, a random rotation, one of two random patterns,
// a small random rise, and a position at a random distance (up to the
// radius) in a random direction from the effect. Every frame the puffs are
// moved; the effect ends when none is left.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned char _pad_8[9];
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

class classEFC11 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mRadius;        // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    void efc1103_powder_smoke_screen(void);
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void Vu0_make_matrix_XY(void *, short, short);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1103_pckt_powder_smoke_screen_move(void);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR ((float *)0x70000000)
#define SPR_ROT ((float (*)[4])0x70000200)

void classEFC11::efc1103_powder_smoke_screen(void)
{
    float * pFrnd = DAT_004272f0;
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int ctr;

    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 32, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0++;
    case 1:
        pSys = mpSys;
        ctr = 4;
        while (ctr--) {
            if ((pPckt = call(pSys))) {
                pPckt->m7 = 2;
                pPckt->mType = 1;
                pPckt->mRgba = mRgba;
                pPckt->mRot = (RAND_STEP() & 0xfff0000) + 0x100;
                pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 7];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                Vu0SetVectorXYZ1(pPckt->mSpd, 0.0f, 0.3f * pFrnd[RAND_STEP() & 0x3f], 0.0f);
                SPR[0] = 0.0f;
                SPR[1] = 0.0f;
                SPR[2] = (float)(RAND_STEP() % ((unsigned short)mRadius << 11)) / 4096.0f;
                ((int *)SPR)[3] = 0;
                Vu0_make_matrix_XY(SPR_ROT, RAND_STEP() >> 3, RAND_STEP() >> 6);
                sceVu0ApplyMatrix(SPR, SPR_ROT, SPR);
                sceVu0AddVector(pPckt->mPos, mPos, SPR);
            } else {
                mRno0++;
                break;
            }
        }
        break;
    case 2:
        break;
    }
    pSys = mpSys;
    if (!move(pSys, (void *)efc1103_pckt_powder_smoke_screen_move)) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
