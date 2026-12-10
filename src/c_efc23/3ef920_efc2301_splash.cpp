// Recovered from c_efc23.cpp: efc2301_splash at 0x3ef920, 1304 bytes.

// Recovered from c_efc23.cpp: classEFC23::efc2301_splash at 0x3ef920, 1304 bytes.
// A drop of blood flying under gravity. Step 0 moves it until its timer runs
// out (then it is removed) or, on its own frame parity, it hits the scenery:
// on a surface that accepts blood (not water or the like) it builds a square
// stain of four vertices on the hit plane, shades it by the light at that
// spot and, on surfaces that also take screen blood, adds a screen splat;
// then it lingers (step 1) and fades out (step 2).

#ifndef RECOVERED_EFC2301_SPLASH_CPP
#define RECOVERED_EFC2301_SPLASH_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classHEAP;
class classLIGHT;
class classSCR_BLOOD;
class classEFFECT;

class classSND_ATR {
public:
    int get_sndatr_id(unsigned char (*pSd_id)[4], float * pos, float field_size);
};

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0xe];
    unsigned char mR;               // +0x20
    unsigned char mG;               // +0x21
    unsigned char mB;               // +0x22
    unsigned char mA;               // +0x23
    unsigned short mSize;           // +0x24
    unsigned short mAngle;          // +0x26
    unsigned char _pad_28[4];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0xb];
    sceVu0FVECTOR *mpFv;            // +0x38
    unsigned char _pad_3c[0xc];
    union {
        unsigned int mDir;          // +0x48
        short mRot[2];
    };
    short mRot_z;                   // +0x4c
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mOld_pos;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    unsigned char _pad_80[0x10];
    float mGravity;                 // +0x90
    unsigned int mAtr_mask;         // +0x94
    unsigned int mScr_mask;         // +0x98
    unsigned short mTimer;          // +0x9c
    unsigned char mScr_type;        // +0x9e
    unsigned char mFrame_odd;       // +0x9f

    void efc2301_splash(void);
};

struct SPR_WORK {
    sceVu0FVECTOR mVtx[4];          // 0x70000000
    unsigned char _pad_40[0x1c0];
    sceVu0FMATRIX mMat;             // 0x70000200
    unsigned char _pad_240[0xa0];
    union {
        float mSize;                // 0x700002e0
        int mCnt;
    };
    float mSize_n;                  // 0x700002e4
};
#define SPR ((SPR_WORK *)0x70000000)

extern unsigned int DAT_004ea14c;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classHEAP DAT_004bd6c0;
extern classLIGHT DAT_00503b80;
extern classSCR_BLOOD DAT_0055f960;

extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float *, float *);
extern "C" void * malloc(classHEAP *, unsigned int, int);
extern "C" void sceVu0ScaleVector(float *v0, float *v1, float t);
extern "C" unsigned int Calc_vector_direction(float *);
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" float get_cover_rate(classLIGHT *, float *);
extern "C" unsigned char entry(classSCR_BLOOD *, classEFC23 *, unsigned char);
void Vu0_make_matrix_YXZ(float (*m)[4], short *ang);

void classEFC23::efc2301_splash(void)
{
    sceVu0FVECTOR * pFv;
    int ret;
    float rate;
    unsigned char sndatr[4] __attribute__((aligned(16)));
    sceVu0FVECTOR vec;

    if (mFrame_odd != (DAT_004ea14c & 1)) {
        Vu0CopyVector(mOld_pos, mPos);
    }
    switch (mRno0) {
    case 0:
        Vu0AddVector(mPos, mPos, mSpd);
        mSpd[1] += mGravity;
        if (--mTimer == 0) {
            mStatus |= 0x8000;
            return;
        }
        if (mFrame_odd != (DAT_004ea14c & 1)) {
            return;
        }
        if ((ret = Adj_scr_line_check(&DAT_004c8ad0, 3, mPos, mOld_pos, mPos, (float *)0x70000010)) == 0) {
            return;
        }
        DAT_004b1f54.get_sndatr_id(&sndatr, mPos, 5.0f);
        if ((mAtr_mask & ret) && sndatr[0] != 6 && sndatr[0] != 5) {
            if ((mpFv = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 64, 16)) == 0) {
                mStatus |= 0x8000;
                return;
            }
            sceVu0ScaleVector(vec, (float *)0x70000010, 5.0f);
            Vu0AddVector(mPos, mPos, vec);
            mDir = Calc_vector_direction((float *)0x70000010);
            mRot_z = mAngle;
            mStatus |= 1;
            SPR->mSize = 0.088387497f * Vu0IntToFloat(mSize);
            SPR->mSize_n = -SPR->mSize;
            Vu0SetVectorXYZ1(SPR->mVtx[0], SPR->mSize_n, SPR->mSize_n, 0.0f);
            Vu0SetVectorXYZ1(SPR->mVtx[1], SPR->mSize, SPR->mSize_n, 0.0f);
            Vu0SetVectorXYZ1(SPR->mVtx[2], SPR->mSize_n, SPR->mSize, 0.0f);
            Vu0SetVectorXYZ1(SPR->mVtx[3], SPR->mSize, SPR->mSize, 0.0f);
            SPR->mVtx[0][3] = SPR->mVtx[1][3] = SPR->mVtx[2][3] = SPR->mVtx[3][3] = 1.0f;
            Vu0_make_matrix_YXZ(SPR->mMat, mRot);
            Vu0CopyVector(SPR->mMat[3], mPos);
            pFv = mpFv;
            SPR->mCnt = 4;
            while (SPR->mCnt-- != 0) {
                sceVu0ApplyMatrix(pFv[SPR->mCnt], SPR->mMat, (float *)(0x70000000 + SPR->mCnt * 16));
            }
            rate = get_cover_rate(&DAT_00503b80, mPos);
            mR = (int)(rate * Vu0IntToFloat(mR));
            mG = (int)(rate * Vu0IntToFloat(mG));
            mB = (int)(rate * Vu0IntToFloat(mB));
            if ((mScr_mask & ret) && !(ret & 0x80)) {
                mRot[0] += 1024;
                entry(&DAT_0055f960, this, mScr_type);
            }
            mTimer = 120;
            mRno0++;
        } else {
            mStatus |= 0x8000;
        }
        break;
    case 1:
        if (--mTimer == 0) {
            mRno0++;
        }
        break;
    case 2:
        if (mA) {
            mA--;
        } else {
            mStatus |= 0x8000;
        }
        break;
    default:
        mStatus |= 0x8000;
        break;
    }
}

#endif
