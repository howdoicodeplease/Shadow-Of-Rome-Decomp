// Recovered from c_effect_common.cpp: entry15_spline_spriteline at 0x1ee330, 964 bytes.
// spline sprite line; sibling of entry14_spline_polyline_h

// classEFFECT::entry15_spline_spriteline  0x1ee330  (964 bytes)
// Draws a line of sprites along the spline through the effect's vertices:
// each spline segment is split into ten steps, and every visible step gets
// a rotating sprite whose alpha fades from the start alpha to the end
// alpha along the line.

#ifndef RECOVERED_ENTRY15_SPLINE_SPRITELINE_CPP
#define RECOVERED_ENTRY15_SPLINE_SPRITELINE_CPP

#include "include/vu0.h"

class classPRIM_OT {
public:
    void entry(void *p, unsigned int pri);
};

struct EFC_TEX;

struct EFC_PAT {
    unsigned int m0;                // +0x0
    unsigned int mUv;               // +0x4
    unsigned int mWh;               // +0x8
};

struct EFC_VTX_HEAD {
    unsigned char mOfs;             // +0x0
    unsigned char mAlpha;           // +0x1
    unsigned char _pad_2[2];
    sceVu0FVECTOR *mpVtx;           // +0x4
    unsigned char _pad_8[2];
    unsigned char mNum;             // +0xa
};

struct SPRT_EX_R_UV {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    EFC_TEX *mpTex_handle;          // +0x10
    short mFlag;                    // +0x14
    unsigned short mClut_no;        // +0x16
    unsigned int mUv;               // +0x18
    unsigned int mWh;               // +0x1c
    unsigned int mPat0;             // +0x20
    unsigned short mRadius;         // +0x24
    short mAngle;                   // +0x26
    int mX;                         // +0x28
    int mY;                         // +0x2c
    int mZ;                         // +0x30
    float mQ;                       // +0x34
};

struct SPR_WORK {
    float mV[4][4];                 // 0x70000000
    float mSpl0[4][4];              // 0x70000040
    float mSpl1[4][4];              // 0x70000080
    float _pad_c0[4][4];
    int mSxyz[16][4];               // 0x70000100
    unsigned char _pad_200[0xa0];
    float mQ[24];                   // 0x700002a0
};
#define SPR ((SPR_WORK *)0x70000000)

class classEFFECT {
public:
    unsigned char _pad_0[18];
    unsigned char mAlpha_type;      // +0x12
    unsigned char mClut_no;         // +0x13
    EFC_TEX *mpTex_handle;          // +0x14
    unsigned int *mpEfd;            // +0x18
    unsigned short *mpSeq;          // +0x1c
    union { unsigned int mRgba; unsigned char mCol[4]; }; // +0x20
    unsigned short mRadius;         // +0x24
    unsigned short mAngle;          // +0x26
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_VTX_HEAD *mpData;           // +0x38
    void entry15_spline_spriteline(void);
};

extern unsigned int DAT_0043c100[];
extern classPRIM_OT DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern SPRT_EX_R_UV *DAT_004ecd3c;
void Set_spline_param(float (*vParam)[4], float (*pVtx)[4]);
void Get_spline_value(float (*pv)[4], float (*vParam)[4], float ratio);
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);

void classEFFECT::entry15_spline_spriteline(void)
{
    EFC_VTX_HEAD *pVh;
    unsigned int pctr;
    unsigned int pnum;
    unsigned int vctr;
    unsigned int pa0;
    unsigned int pa1;
    int zofs;
    int angle;
    float ratio;
    EFC_PAT *pPat;
    SPRT_EX_R_UV *pSprt;

    pVh = mpData;
    pnum = pVh->mNum;
    if (pnum == 0) {
        return;
    }
    pPat = &((EFC_PAT *)(mpEfd + mpEfd[1]))[*mpSeq];
    zofs = mZ_ofs;
    pSprt = DAT_004ecd3c;
    angle = 0;
    for (pctr = 0; pctr < pnum; pctr++) {
        if (pctr == 0) {
            Set_spline_param(SPR->mSpl0, &pVh->mpVtx[0]);
            pa1 = (mCol[3] * (pnum - 1) + pVh->mAlpha) / pnum;
            ratio = 0.0f;
            pa0 = mCol[3];
        } else if (pctr == pnum - 1) {
            Set_spline_param(SPR->mSpl0, &pVh->mpVtx[pctr - 2]);
            pa1 = pVh->mAlpha;
            pa0 = (mCol[3] * (pnum - pctr) + pa1 * pctr) / pnum;
            ratio = 0.666f;
        } else {
            Set_spline_param(SPR->mSpl0, &pVh->mpVtx[pctr - 1]);
            pa0 = (mCol[3] * (pnum - pctr) + pVh->mAlpha * pctr) / pnum;
            pa1 = (mCol[3] * (pnum - (pctr + 1)) + pVh->mAlpha * (pctr + 1)) / pnum;
            ratio = 0.333f;
        }
        for (vctr = 0; vctr < 10; vctr++) {
            Get_spline_value(SPR->mV, SPR->mSpl0, ratio);
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[0], SPR->mV[0], DAT_004d38b0, &SPR->mQ[0], zofs)) {
                pSprt->mTag0 = 0x80000000;
                pSprt->mTag1 = 0x28380154;
                pSprt->mRgba = mRgba;
                ((unsigned char *)&pSprt->mRgba)[3] = (pa0 * (10 - vctr) + pa1 * vctr) / 10;
                pSprt->mUv = pPat->mUv;
                pSprt->mWh = pPat->mWh;
                pSprt->mPat0 = pPat->m0;
                pSprt->mRadius = mRadius;
                pSprt->mAngle = angle;
                pSprt->mX = SPR->mSxyz[0][0];
                pSprt->mY = SPR->mSxyz[0][1];
                pSprt->mZ = SPR->mSxyz[0][2];
                pSprt->mQ = SPR->mQ[0];
                pSprt->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
                pSprt->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
                pSprt->mpTex_handle = mpTex_handle;
                pSprt->mFlag = 0;
                pSprt->mClut_no = mClut_no;
                DAT_004f07f0.entry(pSprt, SPR->mSxyz[0][2] >> 14);
                angle += mAngle;
                pSprt++;
            }
            ratio += 0.0333f;
        }
    }
    DAT_004ecd3c = pSprt;
}

#endif
