// Recovered from c_efc09.cpp: efc0901_halbert at 0x1ce860, 2256 bytes.
// classEFC09::efc0901_halbert, clean C (Vu0IntToFloat/Vu0AddVector/Vu0CopyVectorMove from vu0.h)

// Recovered from c_efc09.cpp: efc0901_halbert at 0x1ce860, 2256 bytes.
// small: clean C

#ifndef RECOVERED_EFC0901_HALBERT_CPP
#define RECOVERED_EFC0901_HALBERT_CPP

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;
class classMOTION_SPLINE;
class classADJ_SCR_MAN;
class classSND_ATR;

struct EFC_PCKT_TABLE {
    unsigned char _pad_0[0x1c];
    int mStart;                     // +0x1c
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[6];
    unsigned char m6;              // +0x06
    signed char m7;                // +0x07
    unsigned char _pad_8[8];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned char *mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

struct EFC0901_PCKT_FREE {
    unsigned char mMode; // +0x0
    unsigned char _pad_1;
    unsigned short mAlpha; // +0x2
    unsigned short mSub; // +0x4
};

struct EFC_OBJ {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x1f];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    float (*mpMatrix)[4];           // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x384 - 0x220];
    EFC_OBJ *mpOwner;               // +0x384
    unsigned char _pad_388[0x5de - 0x388];
    short m5de;                     // +0x5de
    unsigned char _pad_5e0[2];
    short m5e2;                     // +0x5e2
};

class classEFC09 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    EFC_PCKT_TABLE *mpTable;        // +0x18
    unsigned char _pad_1c[4];
    union {
        unsigned int mRgba;         // +0x20
        unsigned char mCol[4];
    };
    unsigned short mLife;           // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS *mpSys;       // +0x38
    unsigned char _pad_3c[8];
    EFC_OBJ *mpModel;               // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mStart;           // +0x50
    sceVu0FVECTOR mPos;             // +0x60
    sceVu0FVECTOR mOfs;             // +0x70
    unsigned char _pad_80[0x10];
    int mTimer;                     // +0x90
    unsigned char _pad_94[0xc];
    unsigned int mFrame;            // +0xa0
    unsigned short mCount;          // +0xa4
    unsigned char mNoFloor;         // +0xa6
    unsigned char mEnd;             // +0xa7
    unsigned char mMotion;          // +0xa8
    void efc0901_halbert(void);
};

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

extern classRANDOM DAT_00544840;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;

extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, void *, void *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" float Vu0_vector_length(float *);
extern "C" EFC_PCKT_POLYGON *call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" float Fpu_normalize(float *, float *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc0901_pckt_move(void);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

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

#define SPR_V(n)  ((float *)(0x70000000 + (n) * 16))
#define SPR_F0    (*(float *)0x700002e0)
#define SPR_U0    (*(unsigned int *)0x700002e0)
#define SPR_U1    (*(unsigned int *)0x700002e4)

void classEFC09::efc0901_halbert(void)
{
    unsigned char sndatr[16];
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT_POLYGON *pPckt;
    EFC0901_PCKT_FREE *pPfree;
    unsigned int result;
    unsigned int i;
    unsigned int div;
    unsigned int frame;

    sceVu0CopyVector(mPos, mStart);
    if (mEnd == 0) {
        if ((mpModel->mFlag & 0x18) || !mpModel->mpOwner) {
            mEnd = 1;
        } else if (mpModel == mpModel->mpOwner) {
            mEnd = 1;
        } else {
            frame = frame_no_get(mpModel->mpOwner->mpMotion, 0);
            if (!(mpModel->mpOwner->mCondition & 0x40000000)) {
                mEnd = 1;
            } else if (mMotion != motion_no_get(mpModel->mpOwner->mpMotion, 0)) {
                mEnd = 1;
            } else if (frame < mFrame && !mpModel->mpOwner->m5de && !mpModel->mpOwner->m5e2) {
                mEnd = 1;
            }
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 128, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (mFrame == frame) {
            break;
        }
        if (mEnd || --mTimer == 0) {
            mRno0 = 2;
            break;
        }
        pSys = mpSys;
        mLife += 28;
        mCount += 10;
        sceVu0ApplyMatrix(SPR_V(0), mpModel->mpMatrix, mOfs);
        if (!Adj_scr_floor_height_check(&DAT_004c8ad0, SPR_V(0), SPR_V(1), SPR_V(2))) {
            mNoFloor = 1;
            break;
        }
        get_sndatr_id(&DAT_004b1f54, sndatr, SPR_V(1), 5.0f);
        if (sndatr[0] == 5 || sndatr[0] == 6) {
            mNoFloor = 1;
            break;
        }
        SPR_V(1)[1] += 10.0f;
        sceVu0CopyVector(mStart, SPR_V(1));
        SPR_V(3)[0] = 0.25f * (SPR_V(1)[0] - mPos[0]);
        SPR_V(3)[1] = 0.25f * (SPR_V(1)[1] - mPos[1]);
        SPR_V(3)[2] = 0.25f * (SPR_V(1)[2] - mPos[2]);
        if (Vu0_vector_length(SPR_V(3)) < 20.0f) {
            mNoFloor |= 2;
        }
        for (div = mNoFloor ? 3 : 0; div < 4; div++) {
            sceVu0FVECTOR v;

            mNoFloor = 0;
            sceVu0ScaleVector(v, SPR_V(3), Vu0IntToFloat(div));
            Vu0AddVector(SPR_V(1), mPos, v);
            SPR_F0 = mpModel->mpMatrix[3][1] - SPR_V(1)[1];
            if (SPR_F0 > 150.0f || SPR_F0 < 0.0f) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if ((pPckt = call(pSys)) != 0) {
                    SPR_V(2)[0] = 25.0f * (rand_float(&DAT_00544840) - 0.5f);
                    SPR_V(2)[1] = 25.0f * rand_float(&DAT_00544840);
                    SPR_V(2)[2] = 25.0f * (rand_float(&DAT_00544840) - 0.5f);
                    SPR_V(2)[3] = 0.0f;
                    Vu0AddVector(pPckt->mPos, SPR_V(1), SPR_V(2));
                    Vu0CopyVectorMove(SPR_V(2), SPR_V(3));
                    SPR_V(2)[1] = 0.0f;
                    Fpu_normalize(SPR_V(2), SPR_V(2));
                    pPckt->mSpd[0] = SPR_V(2)[0];
                    pPckt->mSpd[1] = 0.9f;
                    pPckt->mSpd[2] = SPR_V(2)[2];
                    pPckt->m6 = 0;
                    pPckt->mType = 1;
                    pPckt->mRgba = mRgba;
                    pPckt->mRot = mLife + (RAND_STEP() & 0xfff000f);
                    pPckt->mFlag = 1;
                    pPckt->mpSeq = (unsigned char *)((int *)mpTable + mpTable->mStart);
                    pPckt->mWait = pPckt->mpSeq[2];
                    pPckt->m7 = (RAND_STEP() & 0x1f) - 16;
                    pPfree = (EFC0901_PCKT_FREE *)((unsigned char *)pPckt + 8);
                    pPfree->mMode = 0;
                    pPfree->mAlpha = 0;
                    pPfree->mSub = (mCol[3] << 8) / mCount;
                } else {
                    SPR_V(1)[1] = SPR_V(1)[1];
                }
            }
        }
        break;
    case 2:
        break;
    }
    SPR_U0 = mCol[3] << 8;
    SPR_U1 = SPR_U0 / 24;
    if (mFrame != frame || mEnd) {
        pSys = mpSys;
        result = move(pSys, (void *)efc0901_pckt_move);
        if (!result && mEnd) {
            mStatus |= 0x8000;
            return;
        }
    }
    mFrame = frame;
}

#endif
