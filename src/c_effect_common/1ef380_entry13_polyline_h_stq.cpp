// Recovered from c_effect_common.cpp: entry13_polyline_h_stq at 0x1ef380, 2736 bytes.
// big10 clean C

#ifndef RECOVERED_ENTRY13_POLYLINE_H_STQ_CPP
#define RECOVERED_ENTRY13_POLYLINE_H_STQ_CPP

// Sibling clone of entry10_polyline_stq (0x1f0990) onto entry13_polyline_h_stq (0x1ef380) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_effect_common.cpp: entry13_polyline_h_stq at 0x1f0990, 2728 bytes.

// Recovered from c_effect_common.cpp: entry13_polyline_h_stq at 0x1f0990, 2728 bytes.

#ifndef RECOVERED_ENTRY10_POLYLINE_STQ_CPP
#define RECOVERED_ENTRY10_POLYLINE_STQ_CPP

// classEFFECT::entry13_polyline_h_stq at 0x1f0990, 2728 bytes (c_effect_common.cpp).
// The perspective-textured (STQ) twin of entry12_polyline_h: draws the
// effect's vertex list as a camera-facing ribbon, but the texture runs
// along the line. S steps evenly from s0 to s1 across the vertices (swapped
// when mAngle bit 0 is set); T is t1 on one edge of the ribbon and t0 on the
// other. S and T are scaled by the texture's size bits and multiplied by each
// vertex's Q.
//
// Load-bearing source shapes: both texture-scale inverses go through coef;
// t1 is declared before t0. Verified byte-exact.

#include "include/vu0.h"
extern "C" float sqrtf(float);

class classPRIM_OT;

struct EFC_TEX {
    unsigned char _pad_0[11];
    unsigned char mW_bit;           // +0xb
    unsigned char mH_bit;           // +0xc
};

struct EFC_PAT {
    unsigned char _pad_0[4];
    unsigned short mU;              // +0x4
    unsigned short mV;              // +0x6
    short mW;                       // +0x8
    short mH;                       // +0xa
};

struct EFC_VTX_HEAD {
    unsigned char _pad_0;
    unsigned char mAlpha;           // +0x1
    unsigned char _pad_2[2];
    sceVu0FVECTOR *mpVtx;           // +0x4
    unsigned char _pad_8[2];
    unsigned char mNum;             // +0xa
};

struct POLY_GT_ST {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    EFC_TEX *mpTex_handle;          // +0x10
    short mFlag;                    // +0x14
    unsigned short mClut_no;        // +0x16
};

struct STRIP_XYZ_RGB_ST {
    short mX;                       // +0x0
    short mY;                       // +0x2
    int mZ;                         // +0x4
    unsigned int mRgba;             // +0x8
    float mQ;                       // +0xc
    float mS;                       // +0x10
    float mT;                       // +0x14
};

struct SPR_WORK {
    float mV[16][4];                // 0x70000000
    int mSxyz[16][4];               // 0x70000100
    unsigned char _pad_200[0xa0];
    float mQ[24];                   // 0x700002a0
    float mMat[4][4];               // 0x70000300
    float mScr_x;                   // 0x70000340
    unsigned char _pad_344[0x10];
    float mScr_y;                   // 0x70000354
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
    unsigned int mRgba;             // +0x20
    unsigned short mRadius;         // +0x24
    unsigned short mAngle;          // +0x26
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_VTX_HEAD *mpData;           // +0x38
    void entry13_polyline_h_stq(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern POLY_GT_ST *DAT_004ecd3c;
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

void classEFFECT::entry13_polyline_h_stq(void)
{
    EFC_VTX_HEAD *pVh;
    unsigned int pctr;
    unsigned int pnum;
    unsigned int vnum;
    unsigned int rgba;
    unsigned int a0;
    unsigned int a1;
    int zofs;
    int ox;
    int oy;
    int depth;
    float vsx;
    float vsy;
    float dist;
    float coef;
    float dx;
    float dy;
    float s0;
    float s1;
    float t0;
    float t1;
    float dt;
    EFC_PAT *pPat;
    POLY_GT_ST *pBase;
    STRIP_XYZ_RGB_ST *pStrip;

    pVh = mpData;
    pnum = pVh->mNum;
    if (pnum == 0) {
        return;
    }
    zofs = mZ_ofs;
    for (pctr = 0; pctr < pnum; pctr++) {
        if (pVh->mpVtx[pctr][0] != pVh->mpVtx[pctr + 1][0]) break;
        if (pVh->mpVtx[pctr][1] != pVh->mpVtx[pctr + 1][1]) break;
        if (pVh->mpVtx[pctr][2] != pVh->mpVtx[pctr + 1][2]) break;
    }
    for (; pctr < pnum; pctr++) {
        if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[0], pVh->mpVtx[pctr], DAT_004d38b0, &SPR->mQ[0], zofs) != 0) break;
    }
    if (pctr > pnum - 2) {
        return;
    }
    if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[1], pVh->mpVtx[pctr + 1], DAT_004d38b0, &SPR->mQ[1], zofs) == 0) {
        return;
    }
    depth = SPR->mSxyz[0][2] > SPR->mSxyz[1][2] ? SPR->mSxyz[0][2] : SPR->mSxyz[1][2];
    pPat = &((EFC_PAT *)(mpEfd + mpEfd[1]))[*mpSeq];
    coef = 0.0625f * (float)(unsigned int)mRadius;
    vsx = SPR->mScr_x * coef;
    vsy = SPR->mScr_y * coef;
    coef = 1.0f / (1 << (mpTex_handle->mW_bit + 4));
    s0 = pPat->mU * coef;
    s1 = coef * (pPat->mU + pPat->mW);
    {
        EFC_TEX *pTex = mpTex_handle;
        coef = 1.0f / (1 << (pTex->mH_bit + 4));
    }
    if (mAngle & 1) {
        t1 = pPat->mV * coef;
        t0 = coef * (pPat->mV + pPat->mH);
    } else {
        t0 = pPat->mV * coef;
        t1 = coef * (pPat->mV + pPat->mH);
    }
    dt = (t1 - t0) / pnum;
    pBase = DAT_004ecd3c;
    a0 = *((unsigned char *)this + 0x23);
    a1 = pVh->mAlpha;
    rgba = mRgba & 0xffffff;
    pBase->mTag0 = 0x80000000;
    pBase->mTag1 = 0x7800001c;
    pStrip = (STRIP_XYZ_RGB_ST *)(pBase + 1);
    sceVu0ApplyMatrix(SPR->mV[0], SPR->mMat, pVh->mpVtx[pctr]);
    dx = (float)(SPR->mSxyz[1][0] - SPR->mSxyz[0][0]);
    dy = (float)(SPR->mSxyz[1][1] - SPR->mSxyz[0][1]);
    dist = sqrtf(dx * dx + dy * dy);
    if (dist == 0.0f) {
        oy = 0;
        ox = 0;
    } else {
        coef = 1.0f / (dist * SPR->mV[0][2]);
        ox = (int)(coef * (vsx * dy));
        oy = (int)(coef * (vsy * dx));
    }
    t0 += dt * pctr;
    rgba = (rgba & 0xffffff) | ((a0 * (pnum - pctr) + a1 * pctr) / pnum << 24);
    pctr++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[0][0] - ox;
    pStrip->mY = SPR->mSxyz[0][1] + oy;
    pStrip->mZ = SPR->mSxyz[0][2];
    pStrip->mS = s0 * SPR->mQ[0];
    pStrip->mT = t0 * SPR->mQ[0];
    pStrip->mQ = SPR->mQ[0];
    pStrip++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[0][0] + ox;
    pStrip->mY = SPR->mSxyz[0][1] - oy;
    pStrip->mZ = SPR->mSxyz[0][2];
    pStrip->mS = s1 * SPR->mQ[0];
    pStrip->mT = t0 * SPR->mQ[0];
    pStrip->mQ = SPR->mQ[0];
    pStrip++;
    sceVu0ApplyMatrix(SPR->mV[0], SPR->mMat, pVh->mpVtx[pctr]);
    if (dist == 0.0f) {
        oy = 0;
        ox = 0;
    } else {
        coef = 1.0f / (dist * SPR->mV[0][2]);
        ox = (int)(coef * (vsx * dy));
        oy = (int)(coef * (vsy * dx));
    }
    t0 += dt;
    rgba = (rgba & 0xffffff) | ((a0 * (pnum - pctr) + a1 * pctr) / pnum << 24);
    pctr++;
    vnum = 4;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[1][0] - ox;
    pStrip->mY = SPR->mSxyz[1][1] + oy;
    pStrip->mZ = SPR->mSxyz[1][2];
    pStrip->mS = s0 * SPR->mQ[1];
    pStrip->mT = t0 * SPR->mQ[1];
    pStrip->mQ = SPR->mQ[1];
    pStrip++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[1][0] + ox;
    pStrip->mY = SPR->mSxyz[1][1] - oy;
    pStrip->mZ = SPR->mSxyz[1][2];
    pStrip->mS = s1 * SPR->mQ[1];
    pStrip->mT = t0 * SPR->mQ[1];
    pStrip->mQ = SPR->mQ[1];
    pStrip++;
    for (; pctr <= pnum; pctr++) {
        Vu0CopyVector((float *)SPR->mSxyz[0], (float *)SPR->mSxyz[1]);
        if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[1], pVh->mpVtx[pctr], DAT_004d38b0, &SPR->mQ[1], zofs) == 0) break;
        if (depth < SPR->mSxyz[1][2]) {
            depth = SPR->mSxyz[1][2];
        }
        if (pctr == pnum) {
            t0 = t1;
            rgba = (rgba & 0xffffff) | (a1 << 24);
        } else {
            t0 += dt;
            rgba = (rgba & 0xffffff) | ((a0 * (pnum - pctr) + a1 * pctr) / pnum << 24);
        }
        sceVu0ApplyMatrix(SPR->mV[0], SPR->mMat, pVh->mpVtx[pctr]);
        dx = (float)(((int)dx + (SPR->mSxyz[1][0] - SPR->mSxyz[0][0])) >> 1);
        dy = (float)(((int)dy + (SPR->mSxyz[1][1] - SPR->mSxyz[0][1])) >> 1);
        dist = sqrtf(dx * dx + dy * dy);
        if (dist == 0.0f) {
            oy = 0;
            ox = 0;
        } else {
            coef = 1.0f / (dist * SPR->mV[0][2]);
            ox = (int)(coef * (vsx * dy));
            oy = (int)(coef * (vsy * dx));
        }
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[1][0] - ox;
        vnum += 2;
        pStrip->mY = SPR->mSxyz[1][1] + oy;
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->mS = s0 * SPR->mQ[1];
        pStrip->mT = t0 * SPR->mQ[1];
        pStrip->mQ = SPR->mQ[1];
        pStrip++;
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[1][0] + ox;
        pStrip->mY = SPR->mSxyz[1][1] - oy;
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->mS = s1 * SPR->mQ[1];
        pStrip->mT = t0 * SPR->mQ[1];
        pStrip->mQ = SPR->mQ[1];
        pStrip++;
    }
    pBase->mTag0 = 0x80000000;
    pBase->mTag1 = (vnum << 20) | 0x7800005c;
    pBase->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
    pBase->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
    pBase->mpTex_handle = mpTex_handle;
    pBase->mFlag = 0;
    pBase->mClut_no = mClut_no;
    entry((classPRIM_OT *)&DAT_004f07f0, pBase, depth >> 14);
    DAT_004ecd3c = (POLY_GT_ST *)pStrip;
}


#endif

#endif
