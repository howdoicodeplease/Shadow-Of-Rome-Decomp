// Recovered from c_efc16.cpp: efc1601_move at 0x2e7330, 1380 bytes.
// efc1601_move

#ifndef RECOVERED_EFC1601_MOVE_CPP
#define RECOVERED_EFC1601_MOVE_CPP

// Recovered from efc16.cpp: classEFC16::efc1601_move at 0x2e7330, 1380
// bytes. A stream of sparks along a weapon, from one joint towards one of
// two others. It ends once the object is gone, hidden or no longer flagged
// for it, and is shown while the object is drawn. On frames the object's
// flag bit is set, one spark is emitted: the effect's colour, a random
// rotation and one of two patterns, a small random rise, and a position at
// a random point between the joint and the chosen end joint. The sparks are
// moved every frame.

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

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x181 - 0xe4];
    unsigned char mDisp;           // +0x181
    unsigned char _pad_182[0x320 - 0x182];
    unsigned int mEfc_flag;        // +0x320
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC16 {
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
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x90 - 0x44];
    sceVu0FVECTOR mOfs;            // +0x90
    unsigned char mJnt_no;         // +0xa0
    unsigned char mJnt_end0;       // +0xa1
    unsigned char mJnt_end1;       // +0xa2
    unsigned char mEnd_flag;       // +0xa3
    unsigned char mBit;            // +0xa4
    unsigned char _pad_a5[3];
    float _pad_a8;                 // +0xa8
    unsigned int mMask;            // +0xac
    void efc1601_move(void);
};

extern classRANDOM DAT_00544840;
extern unsigned int DAT_004e481c;
extern unsigned int DAT_004ecd34;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1601_pckt_move(void);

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

#define SPR       ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_RATE  (*(float *)0x700002e0)

void classEFC16::efc1601_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    sceVu0FVECTOR vec;

    if (!mEnd_flag) {
        if (mpObj) {
            if ((mpObj->mFlag & 0x18) || (mpObj->mEfc_flag & (1 << (mBit + 4))) ||
                !(DAT_004e481c & mMask)) {
                mEnd_flag = 1;
            }
            if (!mpObj->mDisp) {
                mStatus &= 0xfffe;
            } else {
                mStatus |= 1;
            }
        } else {
            mEnd_flag = 1;
        }
    } else {
        mStatus |= 1;
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 32, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        if (!(mpObj->mEfc_flag & (1 << mBit))) {
            break;
        }
        if (!(DAT_004ecd34 & 1)) {
            break;
        }
        pSys = mpSys;
        sceVu0CopyMatrix(SPR_ROT, mpObj->mpMtx[mJnt_no]);
        if (!(pPckt = call(pSys))) {
            break;
        }
        pPckt->m8 = 0;
        pPckt->m7 = 1;
        pPckt->mType = 1;
        pPckt->mRgba = mRgba;
        pPckt->mRot = mSize + (RAND_STEP() & 0xfff0000);
        pPckt->mFlag = 1;
        pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 7];
        pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
        ((int *)pPckt->mSpd)[0] = 0;
        pPckt->mSpd[1] = 0.2f + 0.1f * rand_float(&DAT_00544840);
        ((int *)pPckt->mSpd)[2] = 0;
        ((int *)pPckt->mSpd)[3] = 0;
        sceVu0ApplyMatrix(SPR, SPR_ROT, mOfs);
        if ((SPR_RATE = rand_float(&DAT_00544840)) <= 0.5f) {
            sceVu0CopyVector(SPR + 8, mpObj->mpMtx[(unsigned char)mJnt_end0][3]);
        } else {
            SPR_RATE -= 0.5f;
            sceVu0CopyVector(SPR + 8, mpObj->mpMtx[(unsigned char)mJnt_end1][3]);
        }
        SPR_RATE *= 2.0f;
        sceVu0SubVector(SPR + 4, SPR + 8, mpObj->mpMtx[mJnt_no][3]);
        sceVu0ScaleVector(vec, SPR + 4, SPR_RATE);
        Vu0AddVector(pPckt->mPos, SPR, vec);
        break;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1601_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
