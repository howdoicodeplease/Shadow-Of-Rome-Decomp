// Recovered from c_efc0e.cpp: efc0e02_move at 0x1d0990, 1388 bytes.

// Recovered from c_efc0e.cpp: classEFC0E::efc0e02_move at 0x1d0990, 1388 bytes.
// Smoke from a weapon: follows the weapon it is attached to (as efc0e00),
// dropping the weapon link once it is gone or hidden. After allocating its
// packets it emits one puff every eighth frame, shrinking its life counter by
// two each time; each puff gets the effect's colour, a random rotation, one
// of two patterns and a small random offset around the effect position. It
// ends once its life has run out and no packet is left.

#ifndef RECOVERED_EFC0E02_MOVE_CPP
#define RECOVERED_EFC0E02_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned int m8;               // +0x08
    unsigned char _pad_c[4];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

struct WEP_HOLDER {
    unsigned char _pad_0[0x34];
    float mPos[3];                  // +0x34
};

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x2f];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0xa8];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x2b5];
    signed char mType;              // +0x399
    unsigned char _pad_39a[0x176];
    WEP_HOLDER *mpHolder;           // +0x510
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC0E {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[8];
    classWEAPON *mpWep;            // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x20];
    sceVu0FVECTOR mOfs;            // +0x90
    void efc0e02_move(void);
};

extern classRANDOM DAT_00544840;
extern unsigned int DAT_004ecd34;

extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc0e02_pckt_move(void);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// Mersenne Twister draw as a float in [0, 1).
inline float rand_float(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return 2.3283064e-10f * y;
}

#define SPR ((float *)0x70000000)

void classEFC0E::efc0e02_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int result;

    sceVu0CopyVector(mPos_old, mPos);
    if (mpWep != 0) {
        if (!(mpWep->mFlag & 0x18) && !(mpWep->mCondition & 0x400000000UL)) {
            if (mpWep->mType == 6) {
                SPR[0] = mOfs[0] - mpWep->mpHolder->mPos[0];
                SPR[1] = mOfs[1] - mpWep->mpHolder->mPos[1];
                SPR[2] = mOfs[2] - mpWep->mpHolder->mPos[2];
                SPR[3] = 1.0f;
                sceVu0ApplyMatrix(SPR, *mpWep->mpMat, SPR);
            } else {
                sceVu0CopyVector(SPR, mOfs);
                sceVu0ApplyMatrix(SPR, *mpWep->mpMat, SPR);
            }
            sceVu0CopyVector(mPos, SPR);
        } else {
            mpWep = 0;
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 32, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (DAT_004ecd34 & 7) {
            break;
        }
        mSize -= 2;
        if (mSize < 2) {
            mSize = 0;
            mRno0 = 2;
            break;
        }
        pSys = mpSys;
        if (!(pPckt = call(pSys))) {
            break;
        }
        pPckt->m7 = 2;
        pPckt->mType = 1;
        pPckt->mRgba = mRgba;
        pPckt->mRot = mSize + (RAND_STEP() & 0xfff0000);
        pPckt->mFlag = 1;
        pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 7];
        pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
        SPR[0] = 7.0f * (rand_float(&DAT_00544840) - 0.5f);
        SPR[1] = 2.0f * (rand_float(&DAT_00544840) - 0.5f);
        SPR[2] = 7.0f * (rand_float(&DAT_00544840) - 0.5f);
        SPR[3] = 0.0f;
        sceVu0AddVector(pPckt->mPos, mPos, SPR);
        break;
    case 2:
        break;
    }
    result = move(mpSys, (void *)efc0e02_pckt_move);
    if (!result && !mSize) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
