// Recovered from c_efc22.cpp: efc2200_hot_plate at 0x3e9590, 1812 bytes.
// Fable C with vu0.h helper

#ifndef RECOVERED_EFC2200_HOT_PLATE_CPP
#define RECOVERED_EFC2200_HOT_PLATE_CPP

// Recovered from efc22.cpp: classEFC22::efc2200_hot_plate at 0x3e9590,
// 1812 bytes. A hot plate following an object. The first frame allocates
// the plate's four corners. Every frame the effect follows the object; its
// alpha grows with its size up to a limit, and the corners of a square
// (1.25 times the size across) are turned by the effect's angle and placed
// at its position. Every few frames (fewer the larger the plate) it sets a
// heat effect at a random point on a disc under the plate, at a random
// height. It ends with the object or when told to.

#include "include/vu0.h"

class classEFFECT;
class classHEAP;

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;            // +0x90
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC22 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;          // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    float (*mpFv)[4];              // +0x38
    unsigned char _pad_3c[0x48 - 0x3c];
    short mAng[4];                 // +0x48
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mOld_pos;        // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    classOBJ_MODEL * mpObj;        // +0x90
    float mSize;                   // +0x94
    unsigned short mTimer;         // +0x98
    unsigned char mEnd_flag;       // +0x9a
    void efc2200_hot_plate(void);
};

extern int DAT_004bd6c0;
extern classRANDOM DAT_00544840;
// Sine table of 4096 steps.
extern float DAT_0053e840[4096];

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" void next_table(classRANDOM *);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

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

// Table sine and cosine of an angle in radians: adding 1.5 * 2^23 leaves
// the rounded table step in the low bits of the float.
union FLOAT_INT {
    float f;
    int i;
};

inline float tbl_sin(float rad)
{
    FLOAT_INT u;

    u.f = 12582912.0f + 651.8986206054688f * rad;
    return DAT_0053e840[u.i & 0xfff];
}

inline float tbl_cos(float rad)
{
    FLOAT_INT u;

    u.f = 12582912.0f + 651.8986206054688f * rad;
    return DAT_0053e840[(u.i + 1024) & 0xfff];
}

#define SPR       ((float *)0x70000000)
#define SPR_V     ((float (*)[4])0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_ANG   (*(float *)0x700002e0)
#define SPR_DIST  (*(float *)0x700002e4)
#define SPR_CNT   (*(int *)0x700002e8)

void classEFC22::efc2200_hot_plate(void)
{
    float (*pFv)[4];
    sceVu0FVECTOR pos;

    sceVu0CopyVector(mOld_pos, mPos);
    sceVu0CopyVector(mPos, mpObj->mPos);
    switch (mRno0) {
    case 0:
        if (!(mpFv = (float (*)[4])malloc((classHEAP *)&DAT_004bd6c0, 64, 16))) {
            mStatus |= 0x8000;
            return;
        }
        mRno0++;
    case 1:
        break;
    }
    if (232.5f > mSize) {
        mAlpha = (unsigned char)(Vu0FloatToInt(57.5f * mSize / 232.5f) + 57);
    } else {
        mAlpha = 115;
    }
    SPR_ANG = 1.25f * mSize;
    SPR_DIST = -SPR_ANG;
    Vu0SetVectorXYZ1(SPR_V[0], SPR_DIST, SPR_DIST, 0.0f);
    Vu0SetVectorXYZ1(SPR_V[1], SPR_ANG, SPR_DIST, 0.0f);
    Vu0SetVectorXYZ1(SPR_V[2], SPR_DIST, SPR_ANG, 0.0f);
    Vu0SetVectorXYZ1(SPR_V[3], SPR_ANG, SPR_ANG, 0.0f);
    SPR_V[0][3] = SPR_V[1][3] = SPR_V[2][3] = SPR_V[3][3] = 1.0f;
    Vu0_make_matrix_YXZ(SPR_ROT, mAng);
    sceVu0CopyVector(SPR_ROT[3], mPos);
    pFv = mpFv;
    SPR_CNT = 4;
    while (SPR_CNT--) {
        sceVu0ApplyMatrix(pFv[SPR_CNT], SPR_ROT, (float *)(0x70000000 + SPR_CNT * 16));
    }
    if (++mTimer >= Vu0FloatToInt(0.5f + (100.0f - 0.21505377f * mSize))) {
        mTimer = 0;
        SPR_ANG = 6.2831855f * rand_float(&DAT_00544840);
        SPR_DIST = mSize * tbl_sin(0.0055555557f * (3.1415927f * (90.0f * rand_float(&DAT_00544840))));
        pos[0] = SPR_DIST * tbl_sin(SPR_ANG);
        pos[1] = 20.0f + 10.0f * rand_float(&DAT_00544840);
        pos[2] = SPR_DIST * tbl_cos(SPR_ANG);
        pos[3] = 0.0f;
        Vu0AddVector(pos, mPos, pos);
        Set_all_tbl_efc_pos(68, 0x8000, pos);
    }
    if (mEnd_flag || (mpObj->mFlag & 0x18)) {
        mStatus |= 0x8000;
    }
}

#endif
