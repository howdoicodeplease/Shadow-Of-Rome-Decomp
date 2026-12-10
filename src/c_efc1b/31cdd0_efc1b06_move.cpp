// Recovered from c_efc1b.cpp: efc1b06_move at 0x31cdd0, 1436 bytes.
// classEFC1B::efc1b06_move

// efc1b06_move at 0x31cdd0, 1436 bytes (template: efc1601_move).
// classEFC1B::efc1b06_move: drips from a model. Every 10 to 13 frames one
// drop is emitted at a random point on a circle around the middle of two
// joints; the effect ends when the object goes or its life runs out.

#ifndef RECOVERED_EFC1B06_MOVE_CPP
#define RECOVERED_EFC1B06_MOVE_CPP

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
};

// Mersenne Twister state.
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
    union {
        unsigned int mRgba;        // +0x20
        unsigned char mCol[4];     // +0x20 (alpha at +0x23)
    };
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0xa0 - 0x44];
    unsigned char mEnd_flag;       // +0xa0
    unsigned char mPckt_num;       // +0xa1
    unsigned char _pad_a2[4];
    unsigned short mTimer;         // +0xa6
    unsigned char _pad_a8[4];
    float mRadius;                 // +0xac
    int mLife;                     // +0xb0
    void efc1b06_move(void);
};

extern classRANDOM DAT_00544840;
extern float DAT_0053e840[4096];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1b00_pckt_move(void);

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
    return 2.3283064e-10f * rand_uint(pRnd);
}

// Table sine and cosine of an angle in radians.
inline float tbl_sin(float rad)
{
    union { float f; int i; } u;

    u.f = 12582912.0f + 651.8986f * rad;
    return DAT_0053e840[u.i & 0xfff];
}

inline float tbl_cos(float rad)
{
    union { float f; int i; } u;

    u.f = 12582912.0f + 651.8986f * rad;
    return DAT_0053e840[(u.i + 1024) & 0xfff];
}

#define SPR       ((float *)0x70000000)
#define SPR_RATE  (*(float *)0x700002e0)
#define SPR_ANG   (*(unsigned int *)0x700002e4)

void classEFC1B::efc1b06_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    sceVu0FVECTOR vec;

    if (!mEnd_flag) {
        if (mpObj->mFlag & 0x18) {
            mEnd_flag = 1;
        } else if (mLife-- == 0) {
            mEnd_flag = 1;
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mPckt_num, 0)) {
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
        pSys = mpSys;
        if (--mTimer != 0) {
            break;
        }
        mTimer = (RAND_STEP() & 3) + 10;
        if (!(pPckt = call(pSys))) {
            break;
        }
        SPR_RATE = mRadius * rand_float(&DAT_00544840);
        SPR_ANG = rand_uint(&DAT_00544840) & 0xfff;
        SPR[0] = SPR_RATE * tbl_sin(SPR_ANG);
        ((int *)SPR)[1] = 0;
        SPR[2] = SPR_RATE * tbl_cos(SPR_ANG);
        ((int *)SPR)[3] = 0x3f800000;
        Vu0AddVector(SPR + 4, mpObj->mpMtx[1][3], mpObj->mpMtx[4][3]);
        sceVu0ScaleVector(vec, SPR + 4, 0.5f);
        Vu0AddVector(pPckt->mPos, SPR, vec);
        pPckt->mSpd[0] = 0.0f * rand_float(&DAT_00544840);
        ((int *)pPckt->mSpd)[1] = 0;
        pPckt->mSpd[2] = 0.0f * rand_float(&DAT_00544840);
        pPckt->m8 = 0;
        pPckt->m6 = mCol[3];
        pPckt->m7 = 2;
        pPckt->mType = 1;
        pPckt->mRgba = mRgba;
        pPckt->mRot = mSize;
        pPckt->mFlag = 1;
        pPckt->mpSeq = mpEfd + mpEfd[11];
        pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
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
