// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// classEFC1C::efc1c00_move at 0x32ff00, 3600 bytes (c_efc1c.cpp).

#ifndef RECOVERED_EFC1C00_MOVE_CPP
#define RECOVERED_EFC1C00_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;
class classWATER_CTRL;
class classWATER_SURFACE;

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

struct EFC1C00_PCKT_FREE {
    unsigned short m00;
    unsigned short m02;
    unsigned short m04;
};

struct BODY_BURN_TBL {
    signed char mJnt0;
    signed char mJnt1;
    unsigned char mSize;
    unsigned char mScale;
};

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;        // +0x00
    unsigned char _pad_1[0x20 - 1];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    sceVu0FVECTOR mOld;            // +0xa0
    unsigned char _pad_b0[0xe0 - 0xb0];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x310 - 0xe4];
    float mBefore_adj_pos[4];      // +0x310
    unsigned int mEfc_flag;        // +0x320
};

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

class classEFC1C {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    union {
        unsigned int mRgba;        // +0x20
        unsigned char mCol[4];
    };
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x90 - 0x44];
    unsigned char mEnd_flag;       // +0x90
    unsigned char mSize;           // +0x91
    unsigned char mCnt;            // +0x92
    unsigned char _pad_93;
    unsigned char mBit;            // +0x94
    unsigned char _pad_95[3];
    BODY_BURN_TBL * mpTbl;         // +0x98
    float mDist;                   // +0x9c
    unsigned char _pad_a0[4];
    unsigned int mMask;            // +0xa4
    void efc1c00_move(void);
};

struct EFC1C_SPR {
    sceVu0FVECTOR v0;              // +0x000
    sceVu0FVECTOR v1;              // +0x010
    sceVu0FVECTOR v2;              // +0x020
    unsigned char _pad_30[0x280 - 0x30];
    short dir;                     // +0x280
    unsigned char _pad_282[0x2e0 - 0x282];
    float f0;                      // +0x2e0
    float f1;                      // +0x2e4
    float f2;                      // +0x2e8
    float water;                   // +0x2ec
};

#define SPR (*(EFC1C_SPR *)0x70000000)

extern classRANDOM DAT_00544840;
extern unsigned int DAT_004e481c;
extern unsigned int DAT_004ea14c;
extern float DAT_004232f0[];
extern unsigned char DAT_0055f7d0[];

extern "C" int Effect_get_water_height(float *, float *);
extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" float atan2f(float, float);
extern "C" float sqrtf(float);
extern "C" void next_table(classRANDOM *);
extern "C" int Effect_ck_water(float *);
extern "C" classWATER_SURFACE * get_water(classWATER_CTRL *, float *);
extern "C" void add_impulse(classWATER_SURFACE *, float *, float);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

inline unsigned int rand_get(classRANDOM * pRnd)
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

inline float SIN(short a) { return DAT_004232f0[(short)a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[((short)a + 1024) & 0xfff]; }

struct EFC_PCKT_HEAD;

struct EFC_PCKT_SEQ {
    unsigned char _pad_0[2];
    unsigned char m2;  // +0x2
    unsigned char m3;  // +0x3
};

// Unit state: the retail c_efc1c.cpp unit had compiled a function with
// two-operand double arithmetic before these (none of it lands in this file's
// own code, so it is probably a non-inline header function).  From then on
// CodeWarrior keeps a0/a1 away from ordinary temporaries in every later
// function of the unit that uses the double helpers.  This stand-in puts the
// compiler in the same state; it is never called.
double efc1c_unit_double_state(double a, double b)
{
    return a * b;
}

// The shared packet animation step: advances to the next polygon when the
// frame counter runs out and loops back on the loop flag. 0 at the end.
inline unsigned int pckt_move(unsigned char * base)
{
    EFC_PCKT_SEQ * pPckt;

    if (--*(unsigned char *)(base + 0x11) == 0) {
        *(unsigned int *)(base + 0x14) += 4;
        pPckt = (EFC_PCKT_SEQ *)*(unsigned int *)(base + 0x14);
        if (pPckt->m2 == 0) {
            return 0;
        }
        if (pPckt->m3 & 0x10) {
            *(unsigned int *)(base + 0x14) =
                (unsigned int)((unsigned char *)pPckt - (pPckt->m2 << 2));
            *(unsigned char *)(base + 0x11) =
                ((EFC_PCKT_SEQ *)*(unsigned int *)(base + 0x14))->m2;
        } else {
            *(unsigned char *)(base + 0x11) = pPckt->m2;
        }
    }
    return 1;
}

unsigned int efc1c00_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;
    EFC1C00_PCKT_FREE * pPf = (EFC1C00_PCKT_FREE *)(base + 8);

    *(unsigned short *)(base + 0x1c) += *(unsigned short *)(base + 0x08);

    if (*(unsigned short *)(base + 0x0a) <= *(unsigned short *)(base + 0x0c)) {
        return 0;
    }

    pPf->m02 = (unsigned short)(*(unsigned short *)(base + 0x0a) -
                                *(unsigned short *)(base + 0x0c));
    *(unsigned char *)(base + 0x1b) = (unsigned char)(pPf->m02 >> 8);

    if (!pckt_move(base)) {
        return 0;
    }

    Vu0AddVector((float *)(base + 0x20), (float *)(base + 0x30), (float *)(base + 0x20));
    *(float *)(base + 0x34) -= 0.8f;

    return 1;
}

void classEFC1C::efc1c00_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    BODY_BURN_TBL * pTbl;
    EFC1C00_PCKT_FREE * pPf;
    unsigned int result;
    int i;
    int j;
    int s;
    float imp;
    classWATER_SURFACE * psf;
    sceVu0FVECTOR vec;

    result = Effect_get_water_height(mpObj->mPos, &SPR.water);
    if (!mEnd_flag) {
        if (mpObj) {
            if ((mpObj->mBe_flag & 0x18) || result == -1 || (mpObj->mEfc_flag & (1 << (mBit + 4))) || !(DAT_004e481c & mMask)) {
                mEnd_flag = 1;
            }
        } else {
            mEnd_flag = 1;
        }
    }
    if ((mDist = (mpObj->mOld[0] - mpObj->mBefore_adj_pos[0]) * (mpObj->mOld[0] - mpObj->mBefore_adj_pos[0])
               + (mpObj->mOld[2] - mpObj->mBefore_adj_pos[2]) * (mpObj->mOld[2] - mpObj->mBefore_adj_pos[2])) < 1.0f) {
        result = 0;
    } else if (mDist < 17.3889f) {
        s = 1;
    } else {
        s = 0;
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mSize, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        if (result != 1) break;
        mCnt++;
        result = 0;
        if (!(mpObj->mEfc_flag & (1 << mBit))) break;
        if (mCnt & 1) break;
        for (i = 0; mpTbl[i].mJnt0 != -1; i++) {
            for (j = 0; j < 2; j++) {
                pTbl = &mpTbl[i];
                if (!(mpObj->mpMtx[pTbl->mJnt0][3][1] < mpObj->mpMtx[pTbl->mJnt1][3][1])) {
                    Vu0CopyVectorMove(SPR.v0, mpObj->mpMtx[pTbl->mJnt0][3]);
                    Vu0CopyVectorMove(SPR.v1, mpObj->mpMtx[pTbl->mJnt1][3]);
                } else {
                    Vu0CopyVectorMove(SPR.v0, mpObj->mpMtx[pTbl->mJnt1][3]);
                    Vu0CopyVectorMove(SPR.v1, mpObj->mpMtx[pTbl->mJnt0][3]);
                }
                SPR.v1[1] -= 10.0f;
                Vu0SubVector(SPR.v2, SPR.v0, SPR.v1);
                SPR.f1 = SPR.water - SPR.v1[1];
                if (SPR.f1 < 0.0f) continue;
                SPR.f2 = SPR.f1 / SPR.v2[1];
                if (!(SPR.f2 < 1.0f)) continue;
                sceVu0ScaleVector(vec, SPR.v2, SPR.f2);
                Vu0AddVector(SPR.v0, SPR.v1, vec);
                result = 1;
                if (!(pPckt = call(mpSys))) continue;
                SPR.f0 = mpObj->mPos[0] - mpObj->mOld[0];
                SPR.f1 = mpObj->mPos[2] - mpObj->mOld[2];
                SPR.dir = atan2f(SPR.f0, SPR.f1) * 651.8986f;
                if (!(mpObj->mCondition & 1) || SPR.f0 || SPR.f1) {
                    SPR.dir = SPR.dir + (rand_get(&DAT_00544840) & 0x3ff) - 512;
                } else {
                    SPR.dir = rand_get(&DAT_00544840) & 0xfff;
                }
                SPR.f0 = Vu0IntToFloat(pTbl->mSize);
                { double d = SPR.f0 + 0.25f * SPR.f0 * rand_float(&DAT_00544840); SPR.f1 = d + 0.175 * SPR.f0; }
                SPR.v1[0] = SPR.f1 * SIN(SPR.dir);
                SPR.v1[1] = 0.0f;
                SPR.v1[2] = SPR.f1 * COS(SPR.dir);
                SPR.v1[3] = 1.0f;
                Vu0AddVector(pPckt->mPos, SPR.v0, SPR.v1);
                if (mpObj->mEfc_flag & (1 << mBit)) {
                    SPR.f0 = 4.0f * rand_float(&DAT_00544840);
                    pPckt->mSpd[1] = 4.0 * (0.5 - rand_float(&DAT_00544840));
                } else {
                    SPR.f0 = 0.0f;
                    pPckt->mSpd[1] = 3.0 * (0.5 - rand_float(&DAT_00544840));
                }
                pPckt->mSpd[0] = SPR.f0 * SIN(SPR.dir);
                pPckt->mSpd[2] = SPR.f0 * COS(SPR.dir);
                pPf = (EFC1C00_PCKT_FREE *)&pPckt->m8;
                pPf->m00 = (int)(0.175f * Vu0IntToFloat((unsigned char)pTbl->mScale)) >> s;
                pPf->m02 = mCol[3] << 8;
                pPf->m04 = pPf->m02 / 12;
                pPckt->m6 = mCol[3];
                pPckt->mType = 1;
                pPckt->mRgba = mRgba;
                pPckt->mRot = (RAND_STEP() & 0xffff0000) | ((pTbl->mScale << 1) >> s);
                pPckt->mFlag = 1;
                pPckt->mpSeq = mpEfd + mpEfd[((RAND_STEP() >> 6) & 1) + 3];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            }
        }
        break;
    case 2:
        break;
    }
    if (!(DAT_004ea14c & 1) && mDist) {
        if (Effect_ck_water(mpObj->mPos) || result) {
            if ((psf = get_water((classWATER_CTRL *)DAT_0055f7d0, mpObj->mPos))) {
                if (mDist > 225.0f) mDist = 225.0f;
                imp = -sqrtf(mDist) / 2.0f;
                if (imp < -4.0f) imp = -4.0f;
                add_impulse(psf, mpObj->mPos, imp);
            }
        }
    }
    if (!move(mpSys, (void *)efc1c00_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
