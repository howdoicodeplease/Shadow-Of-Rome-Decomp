// Recovered from c_efc1e.cpp: efc1e00_move at 0x352340, 2808 bytes.

#ifndef RECOVERED_EFC1E00_MOVE_CPP
#define RECOVERED_EFC1E00_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[4];
    unsigned short mSize;          // +0x04
    unsigned char _pad_6[10];
    unsigned char mTop[1];         // +0x10
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[6];
    unsigned char mAlpha;          // +0x06
    unsigned char _pad_7[9];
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

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC1E {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    union { unsigned int mRgba; unsigned char mCol[4]; }; // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[2];
    unsigned char mStop;           // +0x2f
    unsigned char _pad_30[8];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x14];
    sceVu0FVECTOR mOfs;            // +0x50
    unsigned char _pad_60[0x30];
    unsigned char mEnd_flag;       // +0x90
    unsigned char _pad_91[3];
    unsigned short mTimer0;        // +0x94
    unsigned short mTimer1;        // +0x96
    float * mpPos;                 // +0x98
    sceVu0FVECTOR mPos;            // +0xa0
    unsigned int mNum;             // +0xb0
    unsigned int mSel;             // +0xb4
    void efc1e00_move(void);
};

extern classRANDOM DAT_00544840;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1e00_pckt_move(void);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

inline unsigned int rand_u32(classRANDOM * pRnd)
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
    return y;
}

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

#define SPR       ((float *)0x70000000)
#define SPR_W     (*(float *)0x700002e0)
#define SPR_H     (*(float *)0x700002e4)

void classEFC1E::efc1e00_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int result;
    int i;
    unsigned char * pPckt_top;
    float * pFrnd;

    if (!mStop) {
        sceVu0CopyVector(mPos, mpPos);
    }
    sceVu0CopyVector(SPR, mPos);
    SPR_W = (int)mSize;
    if (--mTimer0 == 0) {
        mTimer0 = (RAND_STEP() & 0x3f) + 10;
        SPR_H = Vu0IntToFloat((int)mSize >> 2);
        mOfs[0] = SPR_W * rand_float(&DAT_00544840) - SPR_H;
        mOfs[1] = SPR_W * rand_float(&DAT_00544840) - SPR_H;
        mOfs[2] = SPR_W * rand_float(&DAT_00544840) - SPR_H;
    }
    Vu0AddVector(SPR, SPR, mOfs);
    if (--mTimer1 == 0) {
        mTimer1 = (RAND_STEP() & 0xf) + 10;
        mSel = RAND_STEP() % mNum;
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mNum, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        for (i = 0; i < mNum; i++) {
            if (!(pPckt = call(mpSys))) {
                continue;
            }
            pPckt->mPos[0] = SPR[0] + (SPR_W * rand_float(&DAT_00544840) - 0.5f * SPR_W);
            pPckt->mPos[1] = SPR[1] + (SPR_W * rand_float(&DAT_00544840) - 0.5f * SPR_W);
            pPckt->mPos[2] = SPR[2] + (SPR_W * rand_float(&DAT_00544840) - 0.5f * SPR_W);
            pPckt->mPos[3] = 1.0f;
            pPckt->mSpd[0] = 10.0f * rand_float(&DAT_00544840);
            pPckt->mSpd[2] = 10.0f * rand_float(&DAT_00544840);
            pPckt->mSpd[1] = 10.0f * rand_float(&DAT_00544840);
            ((int *)pPckt->mSpd)[3] = 0;
            pPckt->mAlpha = mCol[3];
            pPckt->mType = 1;
            pPckt->mRgba = mRgba;
            pPckt->mRot = (rand_u32(&DAT_00544840) & 0xffff0000) + 64;
            pPckt->mFlag = 1;
            pPckt->mpSeq = mpEfd + mpEfd[2];
            pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
        }
        mEnd_flag = 1;
        mRno0 = 2;
    case 2:
        break;
    }
    pSys = mpSys;
    pPckt_top = pSys->mTop;
    pPckt = (EFC_PCKT_POLYGON *)(pPckt_top + pSys->mSize * mSel);
    sceVu0CopyVector(SPR + 4, pPckt->mPos);
    SPR_H = SPR_W * SPR_W;
    *(unsigned int *)&SPR_W = mSel;
    *(short *)(SPR + 0xa0) = mStop;
    result = move(pSys, (void *)efc1e00_pckt_move);
    if (!result && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
