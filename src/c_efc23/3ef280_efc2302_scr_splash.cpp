// Recovered from c_efc23.cpp: efc2302_scr_splash at 0x3ef280, 860 bytes.

// Recovered from c_efc23.cpp: classEFC23::efc2302_scr_splash at 0x3ef280, 860 bytes.
// Screen splash. On the first frame it allocates four corner vertices,
// pushes the effect 5 units out along its normal, builds a square of half
// width size * 0.0884 facing the normal and turned by a quarter, and hands
// the effect to the screen blood list. It then holds for 120 frames and
// fades out by one alpha step a frame.
//
// The manifest names this function without C++ mangling, so it is written
// as a C function with an explicit object pointer.

#ifndef RECOVERED_EFC2302_SCR_SPLASH_CPP
#define RECOVERED_EFC2302_SCR_SPLASH_CPP

#include "include/vu0.h"

class classEFFECT;
class classHEAP;

class classSCR_BLOOD {
public:
    unsigned char entry(classEFFECT *, unsigned char);
};

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0xe];
    unsigned char mCol[4];          // +0x20
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0xb];
    sceVu0FVECTOR *mpFv;            // +0x38
    unsigned char _pad_3c[0xc];
    short mAng[2];                  // +0x48
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mNorm;            // +0x80
    unsigned short mTimer;          // +0x90
};

extern classHEAP DAT_004bd6c0;
extern classSCR_BLOOD DAT_0055f960;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
void Vu0_make_matrix_YXZ(float (*)[4], short *);

#define SPR_VTX ((sceVu0FVECTOR *)0x70000000)
#define SPR_MAT ((float (*)[4])0x70000200)
#define SPR_F0 (*(float *)0x700002e0)
#define SPR_F1 (*(float *)0x700002e4)
#define SPR_I (*(int *)0x700002e0)

extern "C" void efc2302_scr_splash(classEFC23 *pEfc)
{
    sceVu0FVECTOR *pFv;
    sceVu0FVECTOR vec;

    sceVu0CopyVector(pEfc->mPos_old, pEfc->mPos);
    switch (pEfc->mRno2) {
    case 0:
        if ((pEfc->mpFv = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 64, 16)) == 0) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        sceVu0ScaleVector(vec, pEfc->mNorm, 5.0f);
        Vu0AddVector(pEfc->mPos, pEfc->mPos, vec);
        pEfc->mStatus |= 1;
        SPR_F0 = Vu0IntToFloat(pEfc->mSize) * 0.0883875f;
        SPR_F1 = -SPR_F0;
        Vu0SetVectorXYZ1(SPR_VTX[0], SPR_F1, SPR_F1, 0.0f);
        Vu0SetVectorXYZ1(SPR_VTX[1], SPR_F0, SPR_F1, 0.0f);
        Vu0SetVectorXYZ1(SPR_VTX[2], SPR_F1, SPR_F0, 0.0f);
        Vu0SetVectorXYZ1(SPR_VTX[3], SPR_F0, SPR_F0, 0.0f);
        SPR_VTX[0][3] = SPR_VTX[1][3] = SPR_VTX[2][3] = SPR_VTX[3][3] = 1.0f;
        Vu0_make_matrix_YXZ(SPR_MAT, pEfc->mAng);
        sceVu0CopyVector(SPR_MAT[3], pEfc->mPos);
        pFv = pEfc->mpFv;
        for (SPR_I = 4; SPR_I--;) {
            sceVu0ApplyMatrix(pFv[SPR_I], SPR_MAT, *(sceVu0FVECTOR *)(0x70000000 + SPR_I * 16));
        }
        pEfc->mAng[0] += 0x400;
        DAT_0055f960.entry((classEFFECT *)pEfc, 0);
        pEfc->mTimer = 120;
        pEfc->mRno2++;
        break;
    case 1:
        if (--pEfc->mTimer == 0) {
            pEfc->mRno2++;
        }
        break;
    case 2:
        if (pEfc->mCol[3]) {
            pEfc->mCol[3]--;
        } else {
            pEfc->mStatus |= 0x8000;
        }
        break;
    default:
        pEfc->mStatus |= 0x8000;
        break;
    }
}

#endif
