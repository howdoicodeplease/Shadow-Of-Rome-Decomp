// Recovered from c_efc19.cpp: efc1900_smoke at 0x30bce0, 1568 bytes.
// Smoke emitter: drops the effect when its owner is gone or hidden, then every mWait frames launches one packet from the selected joint with random rotation, sequence and speed, placed at mpPos or at the joint offset plus a random XZ spread. The mSel test is a switch (unfilled delay slots).

#ifndef RECOVERED_EFC1900_SMOKE_CPP
#define RECOVERED_EFC1900_SMOKE_CPP

#include "include/vu0.h"

class classEFC_PCKT_SYS;

struct EFC19_PARAM {
    unsigned char mWait;            // +0x0
    unsigned char mLife;            // +0x1
    unsigned char _pad_2[3];
    unsigned char mSeq_base;        // +0x5
    unsigned char mSeq_num;         // +0x6
    unsigned char mPckt_num;        // +0x7
    unsigned char _pad_8[2];
    unsigned short mSize;           // +0xa
    unsigned char _pad_c[4];
    unsigned int mRgba;             // +0x10
    float mSpd;                     // +0x14
    unsigned char _pad_18[4];
    float mRange_x;                 // +0x1c
    float mRange_z;                 // +0x20
};

struct EFC19_PCKT_FREE {
    int mAlpha_step;                // +0x0
    int m4;                         // +0x4
    unsigned char m8;               // +0x8
};

struct EFC_PCKT_POLYGON_EX {
    unsigned char _pad_0[7];
    unsigned char m7;               // +0x07
    unsigned int mLife;             // +0x08
    unsigned int mRgba_ofs;         // +0x0c
    unsigned char mFlag;            // +0x10
    unsigned char mWait;            // +0x11
    unsigned char mType;            // +0x12
    unsigned char _pad_13;
    unsigned int *mpSeq;            // +0x14
    unsigned int mRgba;             // +0x18
    unsigned int mRot;              // +0x1c
    sceVu0FVECTOR mPos;             // +0x20
    int m30;                        // +0x30
    float mSpd;                     // +0x34
    int m38;                        // +0x38
    int m3c;                        // +0x3c
    EFC19_PCKT_FREE mFree;          // +0x40
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];           // +0xe0
    unsigned char _pad_e4[0x320 - 0xe4];
    unsigned int mEfc_flag;         // +0x320
};

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
};

class classEFC19 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    unsigned int *mpEfd;            // +0x18
    unsigned char _pad_1c[0x2f - 0x1c];
    unsigned char mSel;             // +0x2f
    unsigned char _pad_30[8];
    classEFC_PCKT_SYS *mpSys;       // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL *mpObj;          // +0x40
    unsigned char _pad_44[0x90 - 0x44];
    sceVu0FVECTOR mOfs;             // +0x90
    float *mpPos;                   // +0xa0
    int mWait;                      // +0xa4
    unsigned int mRgba_ofs;         // +0xa8
    EFC19_PARAM *mpParam;           // +0xac
    unsigned int mJnt;              // +0xb0
    unsigned int mBit;              // +0xb4

    void efc1900_smoke(void);
};

extern classRANDOM DAT_00544840;
extern EFC19_PARAM DAT_00469b20[];

extern "C" EFC_PCKT_POLYGON_EX *call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1900_pckt_move(void);

inline unsigned int rand_int(classRANDOM *pRnd)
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

inline float rand_float(classRANDOM *pRnd)
{
    return 2.3283064e-10f * rand_int(pRnd);
}

#define SPR       ((float *)0x70000000)
#define SPR_MAT   ((float (*)[4])0x70000200)

void classEFC19::efc1900_smoke(void)
{
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT_POLYGON_EX *pPckt;
    EFC19_PCKT_FREE *pfree;
    unsigned int result;

    if (!mpObj) {
        mSel = 0xff;
    } else if (mSel != 0xff && ((mpObj->mFlag & 0x18) || (mpObj->mEfc_flag & (1 << (mBit + 4))))) {
        mSel = 0xff;
    }
    switch (mSel) {
    case 0xff:
        break;
    default:
        mpParam = &DAT_00469b20[mSel];
        if (--mWait == 0) {
            mWait = mpParam->mWait;
            if (mpObj->mEfc_flag & (1 << mBit)) {
                pSys = mpSys;
                sceVu0CopyMatrix(SPR_MAT, mpObj->mpMtx[mJnt]);
                if ((pPckt = call(pSys)) != 0) {
                    pPckt->mType = 1;
                    pPckt->mRgba = mpParam->mRgba;
                    pPckt->m7 = ((unsigned char *)pPckt)[0x1b];
                    ((unsigned char *)pPckt)[0x1b] = 0;
                    pfree = &pPckt->mFree;
                    pPckt->mRot = mpParam->mSize + (rand_int(&DAT_00544840) & 0xfff0000);
                    pPckt->mFlag = 1;
                    pPckt->mLife = mpParam->mLife;
                    pPckt->mRgba_ofs = mRgba_ofs;
                    pfree->mAlpha_step = (int)(pPckt->m7 << 24) / (int)mpParam->mLife;
                    pfree->m4 = 0;
                    pfree->m8 = 0;
                    pPckt->mpSeq = mpEfd + mpEfd[mpParam->mSeq_base + rand_int(&DAT_00544840) % mpParam->mSeq_num + 2];
                    pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                    pPckt->m30 = 0;
                    pPckt->mSpd = mpParam->mSpd + 0.2f * rand_float(&DAT_00544840);
                    pPckt->m38 = 0;
                    pPckt->m3c = 0;
                    if (mpPos) {
                        sceVu0CopyVector(pPckt->mPos, mpPos);
                    } else {
                        sceVu0ApplyMatrix(SPR, SPR_MAT, mOfs);
                        SPR[4] = mpParam->mRange_x * (rand_float(&DAT_00544840) - 0.5f);
                        SPR[5] = 0.0f;
                        SPR[6] = mpParam->mRange_z * (rand_float(&DAT_00544840) - 0.5f);
                        SPR[7] = 0.0f;
                        sceVu0AddVector(pPckt->mPos, SPR, SPR + 4);
                    }
                }
            }
        }
        break;
    }
    pSys = mpSys;
    *(classEFC19 **)0x700002e0 = this;
    result = move(pSys, (void *)efc1900_pckt_move);
    if (!result && mSel == 0xff) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
