// Recovered from c_efc06.cpp: efc0600_torch at 0x21b2b0, 3312 bytes.
// big10 C with vu0.h helpers

#ifndef RECOVERED_EFC0600_TORCH_CPP
#define RECOVERED_EFC0600_TORCH_CPP

// classEFC06::efc0600_torch at 0x21b2b0, 3312 bytes (c_efc06.cpp).

#include "include/vu0.h"

struct EFC_VTX_HEAD {
    unsigned char mNum;             // +0x0
    unsigned char mAlpha;           // +0x1
    unsigned char _pad_2;
    unsigned char m3;               // +0x3
    sceVu0FVECTOR *pVtx;            // +0x4
    unsigned char _pad_8[2];
    unsigned char mA;               // +0xa
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x1b - 1];
    unsigned char mMode;            // +0x1b
    unsigned char _pad_1c[0xe0 - 0x1c];
    sceVu0FMATRIX *mpMtx;           // +0xe0
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mKind;            // +0x2
    unsigned char _pad_3[0x397 - 3];
    signed char mType;              // +0x397
};

struct WEP_PARAM {
    unsigned char _pad_0[0xf4];
    float mOfs[3];                  // +0xf4
};

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

class classEFFECT {
public:
    unsigned int vertex_malloc(unsigned int Data);
    void vertex_move(unsigned int Flag);
};

class classEFC06 : public classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;           // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    EFC_VTX_HEAD *mpData;           // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL *mpObj;          // +0x40
    classWEAPON *mpWep;             // +0x44
    unsigned char _pad_48[0x4e - 0x48];
    unsigned char m4E;              // +0x4e
    unsigned char _pad_4f[0x50 - 0x4f];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR mOfs;             // +0x80
    float mSwing;                   // +0x90
    float mY_ofs;                   // +0x94
    unsigned short mDir;            // +0x98
    short mDir_spd;                 // +0x9a
    short mDir_acc;                 // +0x9c
    unsigned short mTimer;          // +0x9e
    unsigned char mMat_no;          // +0xa0
    unsigned char mWait2;           // +0xa1
    unsigned char mSeq;             // +0xa2

    void efc0600_torch(void);
};

extern WEP_PARAM *DAT_004321f0[];
extern classRANDOM DAT_00544840;
extern float DAT_004232f0[];
extern "C" void next_table(classRANDOM *);
unsigned int set_fire_children_efc(float *, classOBJ_MODEL *, classWEAPON *, unsigned char);
float Fpu_vector_length(float *);

extern unsigned int DAT_004ec270;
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

#define FRAND() rand_float(&DAT_00544840)

inline float SIN(short a) { return DAT_004232f0[(short)a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[((short)a + 1024) & 0xfff]; }

#define SPR       ((float *)0x70000000)
#define SPR_LEN   (*(float *)0x700002e0)
#define SPR_RATE  (*(float *)0x700002e4)

inline void vtx_pull(float *dst, float *src, float *dir, float rate)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, dir, rate);
    Vu0AddVector(dst, src, vec);
}

void classEFC06::efc0600_torch(void)
{
    EFC_VTX_HEAD * pVh;
    int ctr;

    if (mpObj != 0 && (mpObj->mMode == 1 || (mpObj->mFlag & 0x18))) {
        mStatus |= 0x8000;
        mAlpha = 0;
        return;
    }
    if (mpObj->mMode == 2) {
        mStatus &= ~1;
    } else {
        mStatus |= 1;
    }
    if (mpWep != 0) {
        if (mpWep->mType == 6) {
            if (mpWep->mKind != 5 && mpWep->mKind != 216) {
                SPR[0] = mOfs[0] - DAT_004321f0[mpWep->mKind]->mOfs[0];
                SPR[1] = mOfs[1] - DAT_004321f0[mpWep->mKind]->mOfs[1];
                SPR[2] = mOfs[2] - DAT_004321f0[mpWep->mKind]->mOfs[2];
            } else {
                sceVu0CopyVector(SPR, mOfs);
            }
        } else {
            sceVu0CopyVector(SPR, mOfs);
        }
    } else {
        sceVu0CopyVector(SPR, mOfs);
    }
    SPR[3] = 1.0f;
    sceVu0ApplyMatrix(mPos, mpObj->mpMtx[mMat_no], SPR);
    mPos[1] += mY_ofs;
    switch (mRno0) {
    case 0:
        if (!vertex_malloc(m4E | 0x17f0600)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
        pVh = mpData;
        sceVu0CopyVector(pVh->pVtx[0], mPos);
        for (ctr = 1; ctr > pVh->mNum; ctr++) {
            Vu0CopyVectorMove(pVh->pVtx[ctr], pVh->pVtx[ctr - 1]);
            pVh->pVtx[ctr][1] += 7.0f + 3.25f * FRAND();
        }
    case 1:
        if (--mTimer == 0) {
            mTimer = mWait2 + (RAND_STEP() & 1);
            SPR[0] = 2.0f * (FRAND() - 0.5f);
            SPR[1] = 2.0f * (FRAND() - 0.5f) - -5.5f;
            SPR[2] = 2.0f * (FRAND() - 0.5f);
            SPR[3] = 1.0f;
            Vu0AddVector(SPR, mPos, SPR);
            set_fire_children_efc(SPR, mpObj, mpWep, mSeq);
        }
        break;
    }
    mpData->mAlpha = mAlpha;
    pVh = mpData;
    if (pVh != 0) {
        for (ctr = pVh->mNum; ctr != 0; ctr--) {
            Vu0CopyVectorMove(pVh->pVtx[ctr], pVh->pVtx[ctr - 1]);
            pVh->pVtx[ctr][1] += 7.0f + 3.25f * FRAND();
            pVh->pVtx[ctr][0] += 2.0833333f * (FRAND() - 0.5f);
            pVh->pVtx[ctr][2] += 2.0833333f * (FRAND() - 0.5f);
        }
        sceVu0CopyVector(pVh->pVtx[0], mPos);
        pVh->pVtx[1][0] += mSwing * SIN(mDir);
        pVh->pVtx[1][2] += mSwing * COS(mDir);
        if (RAND_STEP() & 0) {
            mDir_acc = -mDir_acc;
            mSwing = 7.0f * FRAND();
        }
        mDir_spd += mDir_acc;
        if (mDir_spd > 83) {
            mDir_spd = 83;
        } else if (mDir_spd < -83) {
            mDir_spd = -83;
        }
        mDir += mDir_spd;
        for (ctr = 1; ctr <= pVh->mNum; ctr++) {
            Vu0SubVector(SPR, pVh->pVtx[ctr], pVh->pVtx[ctr - 1]);
            SPR_LEN = Fpu_vector_length(SPR);
            if (SPR_LEN > 16.666666f) {
                SPR_RATE = 16.666666f / SPR_LEN;
                vtx_pull(pVh->pVtx[ctr], pVh->pVtx[ctr - 1], SPR, SPR_RATE);
            }
        }
        pVh->mA = pVh->m3;
    }
    vertex_move(0);
}

#endif
