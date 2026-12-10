// Recovered from c_efc07.cpp: efc0708_whip_light_control at 0x1a7a80, 1044 bytes.
// efc0708_whip_light_control

#ifndef RECOVERED_EFC0708_WHIP_LIGHT_CONTROL_CPP
#define RECOVERED_EFC0708_WHIP_LIGHT_CONTROL_CPP

// Recovered from c_efc07.cpp: classEFC07_LIGHT::efc0708_whip_light_control
// at 0x1a7a80, 1040 bytes. The controller of a whip's light trail. It drops
// both objects once either is hidden or dying. The first frame sizes the
// trail from the whip's joint count (four points per joint, less three),
// allocates the points, and emits one light core per point. Every frame it
// rebuilds the points along the whip's joints, the three between two joints
// interpolated, and marks each point that is more than 2 units from the
// last marked one; the cores read the marks. It frees the points and ends
// once either object is gone.

#include "include/vu0.h"

class classEFFECT;
class classEFC_SYS_COMMON;
class classHEAP;

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xba - 1];
    unsigned short mJnt_num;       // +0xba
    unsigned char _pad_bc[0xe0 - 0xbc];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEFC07_LIGHT {
public:
    unsigned char _pad_0[4];
    unsigned int mAttr;            // +0x04
    unsigned char _pad_8[8];
    unsigned short mStatus;        // +0x10
    unsigned char m12;             // +0x12
    unsigned char m13;             // +0x13
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    float (*mpVtx)[4];             // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    classOBJ_MODEL * mpWep;        // +0x44
    unsigned char _pad_48[0x90 - 0x48];
    unsigned int mMark[4];         // +0x90
    unsigned char _pad_a0[4];
    unsigned short mNum;           // +0xa4
    void efc0708_whip_light_control(void);
};

// A light core packet (classEFC07_LIGHT as well).
struct EFC07_CORE {
    unsigned char _pad_0[0x12];
    unsigned char m12;             // +0x12
    unsigned char m13;             // +0x13
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int mRgba;            // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[0xa0 - 0x26];
    classEFC07_LIGHT * mpCtrl;     // +0xa0
    unsigned char _pad_a4[2];
    unsigned short mNo;            // +0xa6
};

extern int DAT_004bd6c0;
extern int DAT_004e7490;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" EFC07_CORE * call(classEFC_SYS_COMMON *, unsigned long);
extern "C" void free(classHEAP *, void *);

#define SPR ((float *)0x70000000)

void classEFC07_LIGHT::efc0708_whip_light_control(void)
{
    unsigned int ctr;
    float dist;
    float coef;
    float (*pVtx)[4];
    float (*pWmat)[4][4];
    EFC07_CORE * pEfc;

    if (mpObj && mpWep) {
        if ((mpObj->mFlag & 0x18) || (mpWep->mFlag & 0x18)) {
            mpObj = 0;
            mpWep = 0;
        }
    }
    switch (mRno0) {
    case 0:
        if (!mpObj || !mpWep) {
            mStatus |= 0x8000;
            return;
        }
        mNum = (mpWep->mJnt_num - 1) * 4 - 3;
        if (!(mpVtx = (float (*)[4])malloc((classHEAP *)&DAT_004bd6c0, mNum << 4, 16))) {
            mStatus |= 0x8000;
            return;
        }
        for (ctr = 0; ctr < mNum; ctr++) {
            if ((pEfc = call((classEFC_SYS_COMMON *)&DAT_004e7490,
                             (((unsigned long)mAttr & 0xffffffffUL) << 32) | 0x9070002))) {
                pEfc->mRgba = mRgba;
                ((unsigned char *)&pEfc->mRgba)[3] = 16;
                pEfc->m12 = m12;
                pEfc->m13 = m13;
                pEfc->mSize = 96;
                pEfc->mpCtrl = this;
                pEfc->mNo = ctr;
            }
        }
        mRno0 = 1;
    case 1:
        if (!mpObj || !mpWep) {
            free((classHEAP *)&DAT_004bd6c0, mpVtx);
            mpVtx = 0;
            mRno0 = 2;
            return;
        }
        pWmat = mpWep->mpMtx;
        pVtx = mpVtx;
        sceVu0CopyVector(pVtx[0], pWmat[1][3]);
        sceVu0CopyVector(SPR, pVtx[0]);
        mMark[0] = 1;
        mMark[1] = 0;
        mMark[2] = 0;
        mMark[3] = 0;
        for (ctr = 1; ctr < mNum; ctr++) {
            if (!(ctr & 3)) {
                Vu0CopyVectorMove(pVtx[ctr], pWmat[(ctr >> 2) + 1][3]);
            } else {
                coef = 0.25f * (float)(ctr & 3);
                sceVu0ScaleVector(SPR + 4, pWmat[(ctr >> 2) + 1][3], 1.0f - coef);
                sceVu0ScaleVector(SPR + 8, pWmat[(ctr >> 2) + 2][3], coef);
                Vu0AddVector(pVtx[ctr], SPR + 4, SPR + 8);
                pVtx[ctr][3] = 1.0f;
            }
            Vu0SubVector(SPR + 4, SPR, pVtx[ctr]);
            dist = SPR[4] * SPR[4] + SPR[5] * SPR[5] + SPR[6] * SPR[6];
            if (dist > 4.0f) {
                mMark[ctr >> 5] |= 1 << (ctr & 0x1f);
                Vu0CopyVectorMove(SPR, pVtx[ctr]);
            }
        }
        break;
    case 2:
        mStatus |= 0x8000;
        return;
    }
}

#endif
