// Recovered from c_efc1b.cpp: efc1b07_move at 0x31c810, 1468 bytes.
// Fable C with vu0.h helper

// Recovered from c_efc1b.cpp: efc1b07_move at 0x31c810, 1468 bytes.

#ifndef RECOVERED_EFC1B07_MOVE_CPP
#define RECOVERED_EFC1B07_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[6];
    unsigned char m6;              // +0x06
    unsigned char m7;              // +0x07
    unsigned int m8;               // +0x08
    unsigned char _pad_c[4];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned char mRgba[4];        // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x30 - 1];
    unsigned long mCondition;      // +0x30
    unsigned char _pad_38[0xe0 - 0x38];
    float (*mpMtx)[4][4];          // +0xe0
};

class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x90 - 0x44];
    sceVu0FVECTOR mOfs;            // +0x90
    unsigned char mEnd_flag;       // +0xa0
    unsigned char _pad_a1[2];
    unsigned char mJnt_no;         // +0xa3
    unsigned short mRange;         // +0xa4
    unsigned short mTimer;         // +0xa6
    void efc1b07_move(void);
};

extern classRANDOM DAT_00544840;
extern unsigned char DAT_00551403;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1b00_pckt_move(void);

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

void classEFC1B::efc1b07_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int result;
    unsigned char tmp;
    float * pFrnd;

    if (!mEnd_flag) {
        if ((mpObj->mFlag & 0x18) || (mpObj->mCondition & 0x1000000000UL)) {
            mEnd_flag = 1;
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 43, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mTimer = 1;
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        if (DAT_00551403 & 1) {
            break;
        }
        if (--mTimer) {
            break;
        }
        mTimer = 3;
        if (!(pPckt = call(mpSys))) {
            break;
        }
        SPR[4] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(mRange);
        SPR[5] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(mRange);
        SPR[6] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(mRange);
        SPR[7] = 0.0f;
        Vu0AddVector(SPR, SPR + 4, mOfs);
        sceVu0ApplyMatrix(pPckt->mPos, mpObj->mpMtx[(unsigned char)mJnt_no], SPR);
        pPckt->mSpd[0] = 0.0f * rand_float(&DAT_00544840);
        pPckt->mSpd[1] = 0.0f;
        pPckt->mSpd[2] = 0.0f * rand_float(&DAT_00544840);
        pPckt->m8 = 0;
        pPckt->m6 = ((unsigned char *)&mRgba)[3];
        pPckt->m7 = 1;
        pPckt->mType = 1;
        *(unsigned int *)pPckt->mRgba = mRgba;
        pPckt->mRot = 192;
        pPckt->mFlag = 1;
        pPckt->mpSeq = mpEfd + mpEfd[11];
        pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
        if (DAT_00551403 & 0x20) {
            tmp = pPckt->mRgba[0];
            pPckt->mRgba[0] = pPckt->mRgba[1];
            pPckt->mRgba[1] = tmp;
        }
        break;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1b00_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
