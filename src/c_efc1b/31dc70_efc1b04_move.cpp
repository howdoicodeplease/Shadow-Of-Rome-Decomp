// Recovered from c_efc1b.cpp: efc1b04_move at 0x31dc70, 2028 bytes.
// classEFC1B::efc1b04_move

// efc1b04_move at 0x31dc70, 2028 bytes (template: efc1b06_move).
// classEFC1B::efc1b04_move: blood from a wound. Every 32 frames one drop is
// emitted at a random point between two joints of a random table entry,
// with a random offset scaled by the entry, and a child effect is started.

#ifndef RECOVERED_EFC1B04_MOVE_CPP
#define RECOVERED_EFC1B04_MOVE_CPP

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
    unsigned char mTbl_num;        // +0xa2
    unsigned char mKind;           // +0xa3
    unsigned char _pad_a4[2];
    unsigned short mTimer;         // +0xa6
    BODY_BLOOD_TBL * mpTbl;        // +0xa8
    float mRadius;                 // +0xac
    int mLife;                     // +0xb0
    void efc1b04_move(void);
};

extern classRANDOM DAT_00544840;
extern float DAT_0053e840[4096];
extern float DAT_004232f0[4096];

class classEFC_SYS_COMMON {
public:
    void * call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern unsigned char DAT_00551403;
extern "C" void efc1b01_init(classEFC1B *, int);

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

// Start the child blood effect on the same object and table.
inline void set_blood_child(classOBJ_MODEL * pObj, BODY_BLOOD_TBL * pTbl)
{
    classEFC1B * pEfc;

    if (DAT_00551403 & 1) {
        return;
    }
    if (pObj != 0 && pTbl != 0) {
        pEfc = (classEFC1B *)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x11b0002);
        if (pEfc != 0) {
            pEfc->mpObj = pObj;
            pEfc->mpTbl = pTbl;
            efc1b01_init(pEfc, 1);
        }
    }
}

#define SPR       ((float *)0x70000000)
#define SPR_RATE  (*(float *)0x700002e0)

void classEFC1B::efc1b04_move(void)
{
    EFC_PCKT_POLYGON * pPckt;
    BODY_BLOOD_TBL * pTbl;
    sceVu0FVECTOR vec;
    unsigned char c;
    float * pPos;

    if (!mEnd_flag) {
        if ((mpObj->mFlag & 0x18) || !(mpObj->mStatus_flag & 0x100000000000)) {
            mEnd_flag = 1;
        }
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 19, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        mTimer++;
        if (DAT_00551403 & 1) {
            break;
        }
        if (!(mTimer & 0x1f)) {
            pTbl = &mpTbl[rand_uint(&DAT_00544840) % mTbl_num];
            if ((pPckt = call(mpSys)) != 0) {
                SPR_RATE = rand_float(&DAT_00544840);
                Vu0SubVector(SPR, mpObj->mpMtx[pTbl->mJnt1][3], mpObj->mpMtx[pTbl->mJnt0][3]);
                pPos = mpObj->mpMtx[pTbl->mJnt0][3];
                sceVu0ScaleVector(vec, SPR, SPR_RATE);
                Vu0AddVector(SPR, pPos, vec);
                SPR[4] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                SPR[5] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                SPR[6] = (rand_float(&DAT_00544840) - 0.5f) * Vu0IntToFloat(pTbl->mRange);
                SPR[7] = 0.0f;
                Vu0AddVector(pPckt->mPos, SPR + 4, SPR);
                pPckt->mSpd[0] = 0.0f * rand_float(&DAT_00544840);
                ((int *)pPckt->mSpd)[1] = 0;
                pPckt->mSpd[2] = 0.0f * rand_float(&DAT_00544840);
                pPckt->m8 = 0;
                pPckt->m6 = mCol[3];
                pPckt->m7 = 1;
                pPckt->mType = 1;
                pPckt->mRgba = mRgba;
                pPckt->mRot = 128;
                pPckt->mFlag = 1;
                pPckt->mpSeq = mpEfd + mpEfd[12];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                if (DAT_00551403 & 0x20) {
                    c = ((unsigned char *)&pPckt->mRgba)[0];
                    ((unsigned char *)&pPckt->mRgba)[0] = ((unsigned char *)&pPckt->mRgba)[1];
                    ((unsigned char *)&pPckt->mRgba)[1] = c;
                }
            }
        }
        if (!(mTimer & 0x1f)) {
            set_blood_child(mpObj, mpTbl);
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
