// Recovered from c_efc1a.cpp: efc1a00_move at 0x31a490, 2856 bytes.
// efc1a00_move: fire on a burning body, one flame per table entry every four frames

// efc1a00_move at 0x31a490, 2856 bytes (template: efc1a01_move).
// classEFC1A::efc1a00_move: fire on a burning body. Every four frames one
// flame is emitted for each table entry, at a random point between the
// entry's two joints. Half of the flames stay attached to the joint, the
// others are placed in the world and fall.

#ifndef RECOVERED_EFC1A00_MOVE_CPP
#define RECOVERED_EFC1A00_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned int m8;               // +0x08
    float (*mpMtx)[4];             // +0x0c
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

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x20 - 1];
    unsigned long mStatus_flag;    // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    float (*mpMtx)[4][4];          // +0xe0
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

struct BODY_BURN_TBL {
    signed char mJnt0;             // +0x0
    signed char mJnt1;             // +0x1
    unsigned char mRange;          // +0x2
    unsigned char mRot;            // +0x3
};

class classEFC1A {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[4];
    float mAng[2];                 // +0x48
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    unsigned char mEnd_flag;       // +0x90
    unsigned char mPckt_num;       // +0x91
    unsigned char mWait;           // +0x92
    unsigned char _pad_93;
    unsigned char _pad_94[4];
    BODY_BURN_TBL * mpTbl;         // +0x98
    void efc1a00_move(void);
};

extern classRANDOM DAT_00544840;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1a00_pckt_move(void);
extern "C" void sceVu0ScaleVector(float *, float *, float);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// Mersenne Twister draw.
inline unsigned int rand_uint(classRANDOM * pRnd)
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

#define SPR       ((float *)0x70000000)
#define SPR_RATE  (*(float *)0x700002e0)

void classEFC1A::efc1a00_move(void)
{
    EFC_PCKT_POLYGON * pPckt;
    BODY_BURN_TBL * pTbl;
    int i;
    float * pPos;

    if (!mEnd_flag) {
        if ((mpObj->mFlag & 0x18) || !(mpObj->mStatus_flag & 0x20000000000)) {
            mEnd_flag = 1;
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mPckt_num, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mWait = 1;
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        if (--mWait != 0) {
            break;
        }
        mWait = 4;
        for (i = 0; mpTbl[i].mJnt0 != -1; i++) {
            pTbl = &mpTbl[i];
            if ((pPckt = call(mpSys)) != 0) {
                SPR_RATE = rand_float(&DAT_00544840);
                Vu0SubVector(SPR, mpObj->mpMtx[pTbl->mJnt1][3], mpObj->mpMtx[pTbl->mJnt0][3]);
                if ((pPckt->m8 = RAND_STEP() & 1) != 0) {
                    sceVu0FVECTOR vec;

                    SPR[4] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[5] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[6] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[7] = 0.0f;
                    sceVu0ScaleVector(vec, SPR, SPR_RATE);
                    Vu0AddVector(pPckt->mSpd, SPR + 4, vec);
                    pPckt->mSpd[3] = 1.0f;
                    pPckt->mpMtx = mpObj->mpMtx[(signed char)pTbl->mJnt0];
                } else {
                    sceVu0FVECTOR vec;

                    pPos = mpObj->mpMtx[pTbl->mJnt0][3];
                    sceVu0ScaleVector(vec, SPR, SPR_RATE);
                    Vu0AddVector(SPR, pPos, vec);
                    SPR[4] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[5] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[6] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                    SPR[7] = 0.0f;
                    Vu0AddVector(pPckt->mPos, SPR + 4, SPR);
                    pPckt->mSpd[0] = 0.8f * (rand_float(&DAT_00544840) - 0.5f);
                    ((int *)pPckt->mSpd)[1] = 0xbf800000;
                    pPckt->mSpd[2] = 0.8f * (rand_float(&DAT_00544840) - 0.5f);
                }
                pPckt->m7 = 0;
                pPckt->mType = 0;
                pPckt->mRgba = mRgba;
                pPckt->mRot = (pTbl->mRot << 4) + (RAND_STEP() & 0xfff0000);
                pPckt->mFlag = 1;
                pPckt->mpSeq = mpEfd + mpEfd[6];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            }
        }
        break;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1a00_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
