// Recovered from c_efc1b.cpp: efc1b01_init at 0x31fb90, 1476 bytes.
// efc1b01_init: start one blood drop on the floor under a random joint pair

// efc1b01_init at 0x31fb90, 1476 bytes (template: efc1b04_move).
// classEFC1B::efc1b01_init: start one blood drop. It picks a random table
// entry, takes a random point between the entry's two joints plus a random
// offset, and drops it to the floor; with no floor close below, the drop is
// made invisible.

#ifndef RECOVERED_EFC1B01_INIT_CPP
#define RECOVERED_EFC1B01_INIT_CPP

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

struct BODY_BLOOD_TBL {
    signed char mJnt0;             // +0x0
    signed char mJnt1;             // +0x1
    unsigned char mRange;          // +0x2
    unsigned char _pad_3;
};

struct EFD_SEQ {
    unsigned char _pad_0[2];
    unsigned char mPri;            // +0x2
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mType;           // +0x12
    unsigned char mKind;           // +0x13
    unsigned char _pad_14[4];
    unsigned int * mpEfd;          // +0x18
    EFD_SEQ * mpSeq;               // +0x1c
    union {
        unsigned int mRgba;        // +0x20
        unsigned char mCol[4];     // +0x20 (alpha at +0x23)
    };
    union {
        unsigned int mSize;        // +0x24
        struct {
            unsigned short mSize_lo;
            unsigned short mSize_hi;   // +0x26
        } s;
    };
    short mOt;                     // +0x28
    unsigned char mPri;            // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[4];
    int mDir;                      // +0x48
    unsigned short mRot;           // +0x4c
    unsigned char m4e;             // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0xa2 - 0x60];
    unsigned char mTbl_num;        // +0xa2
    unsigned char _pad_a3[5];
    BODY_BLOOD_TBL * mpTbl;        // +0xa8
    void efc1b01_init(unsigned char kind);
};

class classADJ_SCR_MAN;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, void *, void *);
extern "C" int Calc_vector_direction(float *);
extern "C" void sceVu0ScaleVector(float *, float *, float);

extern classRANDOM DAT_00544840;
extern float DAT_0053e840[4096];
extern float DAT_004232f0[4096];

class classEFC_SYS_COMMON {
public:
    void * call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern unsigned char DAT_00551403;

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

void classEFC1B::efc1b01_init(unsigned char kind)
{
    BODY_BLOOD_TBL * pTbl;
    sceVu0FVECTOR vec;
    float * pPos;

    mStatus |= 0x47;
    mRgba = kind ? 0x7f00007f : 0x7f7f7f7f;
    mKind = 0;
    mSize = (RAND_STEP() & 0xfff0000) + (kind ? 65 : 129);
    mRno0 = 0;
    mType = 1;
    m4e = 2;
    mOt = -5;
    mpSeq = (EFD_SEQ *)((char *)mpEfd + mpEfd[10] * 4);
    mPri = mpSeq->mPri;
    while (mpTbl[mTbl_num].mJnt0 != -1) {
        mTbl_num++;
    }
    pTbl = &mpTbl[rand_uint(&DAT_00544840) % mTbl_num];
    SPR_RATE = rand_float(&DAT_00544840);
    Vu0SubVector(SPR, mpObj->mpMtx[pTbl->mJnt1][3], mpObj->mpMtx[pTbl->mJnt0][3]);
    pPos = mpObj->mpMtx[pTbl->mJnt0][3];
    sceVu0ScaleVector(vec, SPR, SPR_RATE);
    Vu0AddVector(SPR, pPos, vec);
    SPR[4] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
    SPR[5] = 0.0f;
    SPR[6] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
    SPR[7] = 0.0f;
    Vu0AddVector(mPos, SPR + 4, SPR);
    if (!Adj_scr_floor_height_check(&DAT_004c8ad0, mPos, SPR, SPR + 4)) {
        mSize = 0;
        mCol[3] = 0;
    } else if (mPos[1] <= 500.0f + SPR[1]) {
        sceVu0CopyVector(mPos, SPR);
        mPos[1] += 4.0f;
        mDir = Calc_vector_direction(SPR + 4);
        mRot = s.mSize_hi;
    } else {
        mSize = 0;
        mCol[3] = 0;
    }
    if (kind == 1 && (DAT_00551403 & 0x20)) {
        unsigned char c = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = c;
    }
}

#endif
