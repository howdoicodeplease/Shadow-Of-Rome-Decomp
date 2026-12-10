// Recovered from c_effect_common.cpp: entry12_polyline_h at 0x1efe30, 2172 bytes.

#ifndef RECOVERED_ENTRY12_POLYLINE_H_CPP
#define RECOVERED_ENTRY12_POLYLINE_H_CPP

// classEFFECT::entry12_polyline_h at 0x1efe30, 2172 bytes (c_effect_common.cpp).
// Draws the effect's vertex list as a camera-facing ribbon (a GS triangle
// strip). Leading duplicate vertices and vertices that fail projection are
// skipped; with fewer than two usable vertices nothing is drawn. Each vertex
// gives two strip points pushed apart along the screen-space normal of the
// line, scaled by mRadius/16 and the depth; the normal is averaged with the
// previous segment. Alpha fades from mRgba's alpha to the vertex head's
// alpha along the line, the V texture coordinate steps evenly between the
// pattern's top and bottom (swapped when mAngle bit 0 is set), and the
// packet is entered at the farthest vertex depth.
//
// Load-bearing source shapes: the start depth is a ternary max; dv is
// computed before pBase is loaded; the loop copy is Vu0CopyVector; in the
// loop `vnum += 2` comes after the first X store and the zero offsets are
// written oy first. Verified byte-exact.

#include "include/vu0.h"
extern "C" float sqrtf(float);

class classPRIM_OT;

struct EFC_TEX;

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

struct POLY_GT_UV {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    EFC_TEX *mpTex_handle;          // +0x10
    short mFlag;                    // +0x14
    unsigned short mClut_no;        // +0x16
};

struct STRIP_XYZ_RGB_UV {
    short mX;                       // +0x0
    short mY;                       // +0x2
    int mZ;                         // +0x4
    unsigned int mRgba;             // +0x8
    unsigned short mU;              // +0xc
    unsigned short mV;              // +0xe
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
    void entry12_polyline_h(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern POLY_GT_UV *DAT_004ecd3c;
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

void classEFFECT::entry12_polyline_h(void)
{
    EFC_VTX_HEAD *pVh;
    unsigned int pctr;
    unsigned int pnum;
    unsigned int vnum;
    unsigned int u0;
    unsigned int u1;
    unsigned int rgba;
    unsigned int a0;
    unsigned int a1;
    int v0;
    int v1;
    int dv;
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
    EFC_PAT *pPat;
    POLY_GT_UV *pBase;
    STRIP_XYZ_RGB_UV *pStrip;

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
    u0 = pPat->mU;
    u1 = u0 + pPat->mW;
    if (mAngle & 1) {
        v1 = pPat->mV;
        v0 = v1 + pPat->mH;
    } else {
        v0 = pPat->mV;
        v1 = v0 + pPat->mH;
    }
    dv = (v1 - v0) / (int)pnum;
    pBase = DAT_004ecd3c;
    a0 = *((unsigned char *)this + 0x23);
    a1 = pVh->mAlpha;
    rgba = mRgba & 0xffffff;
    pBase->mTag0 = 0x80000000;
    pBase->mTag1 = 0x7400011c;
    pStrip = (STRIP_XYZ_RGB_UV *)(pBase + 1);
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
    v0 += dv * pctr;
    rgba = (rgba & 0xffffff) | ((a0 * (pnum - pctr) + a1 * pctr) / pnum << 24);
    pctr++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[0][0] - ox;
    pStrip->mY = SPR->mSxyz[0][1] + oy;
    pStrip->mZ = SPR->mSxyz[0][2];
    pStrip->mU = u0;
    pStrip->mV = v0;
    pStrip++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[0][0] + ox;
    pStrip->mY = SPR->mSxyz[0][1] - oy;
    pStrip->mZ = SPR->mSxyz[0][2];
    pStrip->mU = u1;
    pStrip->mV = v0;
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
    v0 += dv;
    rgba = (rgba & 0xffffff) | ((a0 * (pnum - pctr) + a1 * pctr) / pnum << 24);
    pctr++;
    vnum = 4;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[1][0] - ox;
    pStrip->mY = SPR->mSxyz[1][1] + oy;
    pStrip->mZ = SPR->mSxyz[1][2];
    pStrip->mU = u0;
    pStrip->mV = v0;
    pStrip++;
    pStrip->mRgba = rgba;
    pStrip->mX = SPR->mSxyz[1][0] + ox;
    pStrip->mY = SPR->mSxyz[1][1] - oy;
    pStrip->mZ = SPR->mSxyz[1][2];
    pStrip->mU = u1;
    pStrip->mV = v0;
    pStrip++;
    for (; pctr <= pnum; pctr++) {
        Vu0CopyVector((float *)SPR->mSxyz[0], (float *)SPR->mSxyz[1]);
        if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[1], pVh->mpVtx[pctr], DAT_004d38b0, &SPR->mQ[1], zofs) == 0) break;
        if (depth < SPR->mSxyz[1][2]) {
            depth = SPR->mSxyz[1][2];
        }
        if (pctr == pnum) {
            v0 = v1;
            rgba = (rgba & 0xffffff) | (a1 << 24);
        } else {
            v0 += dv;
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
        pStrip->mU = u0;
        pStrip->mV = v0;
        pStrip++;
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[1][0] + ox;
        pStrip->mY = SPR->mSxyz[1][1] - oy;
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->mU = u1;
        pStrip->mV = v0;
        pStrip++;
    }
    pBase->mTag0 = 0x80000000;
    pBase->mTag1 = (vnum << 20) | 0x7400015c;
    pBase->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
    pBase->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
    pBase->mpTex_handle = mpTex_handle;
    pBase->mFlag = 0;
    pBase->mClut_no = mClut_no;
    entry((classPRIM_OT *)&DAT_004f07f0, pBase, depth >> 14);
    DAT_004ecd3c = (POLY_GT_UV *)pStrip;
}

#endif
