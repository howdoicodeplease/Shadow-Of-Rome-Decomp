// Recovered from c_efc11.cpp: efc1102_powder_mark at 0x27b9f0, 680 bytes.
// efc1102_powder_mark

#ifndef RECOVERED_EFC1102_POWDER_MARK_CPP
#define RECOVERED_EFC1102_POWDER_MARK_CPP

// Recovered from efc11.cpp: classEFC11::efc1102_powder_mark at 0x27b9f0,
// 680 bytes. A powder mark left on the ground. The first frame allocates
// its four vertices and builds a quad from the current pattern's size
// scaled by the radius, turned by the effect's direction and placed at its
// position. Then it fades out one alpha step per frame and ends at zero.

#include "include/vu0.h"

class classHEAP;

struct EFC_PAT {
    unsigned char _pad_0[8];
    short w;                       // +0x08
    short h;                       // +0x0a
};

class classEFC11 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned short * mpSeq;        // +0x1c
    unsigned char _pad_20[3];
    unsigned char mA;              // +0x23
    unsigned short mRadius;        // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    sceVu0FVECTOR * mpVertex;      // +0x38
    unsigned char _pad_3c[0x48 - 0x3c];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    void efc1102_powder_mark(void);
};

extern classHEAP DAT_004bd6c0;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);

#define SPR ((sceVu0FVECTOR *)0x70000000)
#define SPR_ROT ((float (*)[4])0x70000200)

void classEFC11::efc1102_powder_mark(void)
{
    EFC_PAT * pPat;
    sceVu0FVECTOR * pFv;
    unsigned int ctr;
    int w;
    int h;

    switch (mRno0) {
    case 0:
        if (!(mpVertex = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 64, 16))) {
            mStatus |= 0x8000;
            return;
        }
        pPat = (EFC_PAT *)((unsigned char *)(mpEfd + mpEfd[1]) + *mpSeq * 12);
        w = (pPat->w * mRadius) >> 16;
        h = (pPat->h * mRadius) >> 16;
        Vu0SetVectorXYZ1(SPR[0], -w, -h, 0.0f);
        Vu0SetVectorXYZ1(SPR[1], w, -h, 0.0f);
        Vu0SetVectorXYZ1(SPR[2], -w, h, 0.0f);
        Vu0SetVectorXYZ1(SPR[3], w, h, 0.0f);
        SPR[0][3] = SPR[1][3] = SPR[2][3] = SPR[3][3] = 0.0f;
        Vu0_make_matrix_YXZ(SPR_ROT, mDir);
        pFv = mpVertex;
        for (ctr = 0; ctr < 4; ctr++) {
            sceVu0ApplyMatrix((float *)(0x70000000 + ctr * 16), SPR_ROT, (float *)(0x70000000 + ctr * 16));
            sceVu0AddVector(pFv[ctr], mPos, (float *)(0x70000000 + ctr * 16));
        }
        mRno0++;
    case 1:
        if (mA <= 0) {
            mStatus |= 0x8000;
            return;
        }
        mA--;
        break;
    }
}

#endif
