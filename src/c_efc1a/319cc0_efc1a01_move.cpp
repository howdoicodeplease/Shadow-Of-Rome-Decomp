// Recovered from c_efc1a.cpp: efc1a01_move at 0x319cc0, 1684 bytes.
// efc1a01_move: fire following an object, one flame a frame on a half sphere

// efc1a01_move at 0x319cc0, 1684 bytes (templates: efc1601_move,
// efc1b00_move).
// classEFC1A::efc1a01_move: fire following an object. Every frame one flame
// is emitted at a random point of a half sphere around the object, turned by
// the effect's rotation. The half sphere's radius comes from the effect size.

#ifndef RECOVERED_EFC1A01_MOVE_CPP
#define RECOVERED_EFC1A01_MOVE_CPP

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
    unsigned char _pad_1[0x20 - 1];
    unsigned long mStatus_flag;    // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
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
    unsigned short mRot;           // +0x94
    void efc1a01_move(void);
};

extern classRANDOM DAT_00544840;
extern float DAT_0053e840[4096];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1a01_pckt_move(void);
extern "C" void Vu0_make_matrix_YXZ(float (*)[4], float *);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);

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

// Table sine and cosine of an angle in radians.
inline float tbl_sin(float rad)
{
    union {
        float f;
        int i;
    } u;

    u.f = 12582912.0f + 651.8986f * rad;
    return DAT_0053e840[u.i & 0xfff];
}

inline float tbl_cos(float rad)
{
    union {
        float f;
        int i;
    } u;

    u.f = 12582912.0f + 651.8986f * rad;
    return DAT_0053e840[(u.i + 1024) & 0xfff];
}

#define SPR       ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_RATE  (*(float *)0x700002e0)
#define SPR_ANG   (*(float *)0x700002e4)
#define SPR_SIN   (*(float *)0x700002e8)

void classEFC1A::efc1a01_move(void)
{
    EFC_PCKT_POLYGON * pPckt;
    int i;
    float r;
    float rot;

    if (!mEnd_flag) {
        if ((mpObj->mFlag & 0x18) || !(mpObj->mStatus_flag & 0x20000000000)) {
            mEnd_flag = 1;
        }
    }
    sceVu0CopyVector(mPos, mpObj->mPos);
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
        mWait = 1;
        SPR_RATE = Vu0IntToFloat(Vu0FloatToInt(0.0883875f * Vu0IntToFloat(mSize)) -
                                 Vu0FloatToInt(Vu0IntToFloat(mRot) / 20.0f));
        for (i = 0; i < 1; i++) {
            if ((pPckt = call(mpSys)) != 0) {
                SPR_ANG = 6.2831855f * rand_float(&DAT_00544840);
                SPR_SIN = tbl_sin(0.0055555557f * (3.1415927f * (90.0f * rand_float(&DAT_00544840))));
                SPR[0] = SPR_SIN * (SPR_RATE * tbl_sin(SPR_ANG));
                SPR[1] = SPR_SIN * (SPR_RATE * tbl_cos(SPR_ANG));
                r = rand_float(&DAT_00544840);
                rot = Vu0IntToFloat(mRot);
                SPR[2] = 0.023076924f * rot * (0.7f + r);
                SPR[3] = 1.0f;
                Vu0_make_matrix_YXZ(SPR_ROT, mAng);
                Vu0CopyVectorMove(SPR_ROT[3], mPos);
                sceVu0ApplyMatrix(pPckt->mPos, SPR_ROT, SPR);
                pPckt->m8 = 0;
                pPckt->m7 = 0;
                pPckt->mType = 1;
                pPckt->mRgba = mRgba;
                pPckt->mRot = mRot + (rand_uint(&DAT_00544840) & 0xffff003f);
                pPckt->mFlag = 1;
                pPckt->mpSeq = mpEfd + mpEfd[7];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            }
        }
        break;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1a01_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
