// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// efc1a02_move at 0x3190d0, 2752 bytes (templates: efc1a00_move,
// efc1a01_move).
// classEFC1A::efc1a02_move: fire on a burning object. Every frame it emits
// the kind's number of flames, in a box or on a disc given by the kind's
// shape table. Half of the flames stay attached to the object, the others
// are placed in the world and fall.

#ifndef RECOVERED_EFC1A02_MOVE_CPP
#define RECOVERED_EFC1A02_MOVE_CPP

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

// Emit shape for each kind of burning thing.
struct BURN_SHAPE {
    unsigned char mBox;            // +0x0
    unsigned char mNum;            // +0x1
    unsigned char _pad_2[2];
    float mRadius;                 // +0x4
    float mWidth;                  // +0x8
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
    unsigned char mKind;           // +0x93
    unsigned short mRot;           // +0x94
    void efc1a02_move(void);
};

extern classRANDOM DAT_00544840;
extern float DAT_0053e840[4096];
extern float DAT_004232f0[4096];
extern BURN_SHAPE DAT_0046b200[];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1a00_pckt_move(void);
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

// Table sine and cosine of a 4096-step angle.
inline float tbl_sin_s(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

inline float tbl_cos_s(short ang)
{
    return DAT_004232f0[(ang + 1024) & 0xfff];
}

#define SPR       ((float *)0x70000000)
#define SPR_RATE  (*(float *)0x700002e0)

// Unit state: the retail c_efc1a.cpp unit had compiled a function with
// two-operand double arithmetic before this one (none of it is in this file's
// own code, so it is probably a non-inline header function).  From then on
// CodeWarrior keeps a0/a1 away from ordinary temporaries in every later
// function of the unit that uses the double helpers.  This stand-in puts the
// compiler in the same state; it is never called.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

void classEFC1A::efc1a02_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    int i;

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
        mWait = 1;
        pSys = mpSys;
        for (i = 0; i < DAT_0046b200[mKind].mNum; i++) {
            if ((pPckt = call(pSys)) != 0) {
                if (DAT_0046b200[mKind].mBox) {
                    SPR[0] = DAT_0046b200[mKind].mWidth * (rand_float(&DAT_00544840) - 0.5);
                    SPR[1] = 20.0f * tbl_sin(Vu0FloatToInt(2048.0 * (rand_float(&DAT_00544840) - 0.5)));
                    SPR[2] = DAT_0046b200[mKind].mRadius * (rand_float(&DAT_00544840) - 0.5);
                    ((int *)SPR)[3] = 0x3f800000;
                } else {
                    SPR_RATE = DAT_0046b200[mKind].mRadius *
                        tbl_sin(0.0055555557f * (3.1415927f * (90.0f * rand_float(&DAT_00544840))));
                    SPR[0] = SPR_RATE * tbl_sin_s(rand_uint(&DAT_00544840) & 0xfff);
                    ((int *)SPR)[1] = 0;
                    SPR[2] = SPR_RATE * tbl_cos_s(rand_uint(&DAT_00544840) & 0xfff);
                    ((int *)SPR)[3] = 0x3f800000;
                }
                if ((pPckt->m8 = RAND_STEP() & 1) != 0) {
                    Vu0CopyVectorMove(pPckt->mSpd, SPR);
                    pPckt->mpMtx = mpObj->mpMtx[0];
                } else {
                    sceVu0ApplyMatrix(pPckt->mPos, mpObj->mpMtx[0], SPR);
                    pPckt->mSpd[0] = 0.8f * (rand_float(&DAT_00544840) - 0.5f);
                    ((int *)pPckt->mSpd)[1] = 0xbf800000;
                    pPckt->mSpd[2] = 0.8f * (rand_float(&DAT_00544840) - 0.5f);
                }
                pPckt->m7 = 0;
                pPckt->mType = 1;
                pPckt->mRgba = mRgba;
                pPckt->mRot = mRot + (RAND_STEP() & 0xfff0000);
                pPckt->mFlag = 1;
                pPckt->mpSeq = mpEfd + mpEfd[6];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            }
        }
        break;
    case 2:
        break;
    }
    pSys = mpSys;
    if (!move(pSys, (void *)efc1a00_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
