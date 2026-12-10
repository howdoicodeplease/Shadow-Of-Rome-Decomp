// Recovered from c_effect_common.cpp: entry05_spline_polyline at 0x1f6910, 3200 bytes.

// Recovered from c_effect_common.cpp: entry05_spline_polyline at 0x1f6910, 3200 bytes.

#ifndef RECOVERED_ENTRY05_SPLINE_POLYLINE_CPP
#define RECOVERED_ENTRY05_SPLINE_POLYLINE_CPP

// Spline polyline: one spline through the vertex list, drawn as a strip
// whose width (mRadius / 16, scaled by the screen matrix at 0x70000340) is
// offset perpendicular to the running screen direction (dx, dy, averaged
// with the previous segment). Same layout and alpha ramp as
// entry04_spline_blur; bit 0 of mAngle mirrors the texture in s.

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
    unsigned char mOfs;             // +0x0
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
    float mV[4][4];                 // 0x70000000
    float mSpl0[4][4];              // 0x70000040
    float mSpl1[4][4];              // 0x70000080
    float _pad_c0[4][4];
    int mSxyz[16][4];               // 0x70000100
    unsigned char _pad_200[0xa0];
    float mQ[24];                   // 0x700002a0
    float mMat[4][4];               // 0x70000300
    float mMat1[4][4];              // 0x70000340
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
    void entry05_spline_polyline(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern STRIP_XYZ_RGB_ST *DAT_004ecd3c;
extern "C" void Set_spline_param(sceVu0FMATRIX vParam, float *pVtx);
extern "C" void Get_spline_value(sceVu0FVECTOR pv, sceVu0FMATRIX vParam, float ratio);
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

void classEFFECT::entry05_spline_polyline(void)
{
    EFC_VTX_HEAD *pVh;
    unsigned int pctr;
    unsigned int pnum;
    unsigned int vctr;
    unsigned int vnum;
    unsigned int vflag;
    unsigned int rgba;
    unsigned int pa0;
    unsigned int pa1;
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
    float ds;
    float sc;
    float t0;
    float t1;
    float ratio0;
    float ratio1;
    EFC_PAT *pPat;
    POLY_GT_ST *pBase;
    STRIP_XYZ_RGB_ST *pStrip;

    pVh = mpData;
    pnum = pVh->mNum;
    if (pnum == 0) {
        return;
    }
    pPat = &((EFC_PAT *)(mpEfd + mpEfd[1]))[*mpSeq];
    coef = 0.0625f * (float)mRadius;
    vsx = SPR->mMat1[0][0] * coef;
    vsy = SPR->mMat1[1][1] * coef;
    ratio0 = 1.0f / (1 << (mpTex_handle->mW_bit + 4));
    ratio1 = 1.0f / (1 << (mpTex_handle->mH_bit + 4));
    if (mAngle & 1) {
        s1 = (unsigned int)pPat->mU * ratio0;
        s0 = ratio0 * (pPat->mU + pPat->mW);
    } else {
        s0 = (unsigned int)pPat->mU * ratio0;
        s1 = ratio0 * (pPat->mU + pPat->mW);
    }
    t0 = ratio1 * (pPat->mV + pPat->mH);
    t1 = (unsigned int)pPat->mV * ratio1;
    ds = 0.1f * (s1 - s0) / pnum;
    rgba = mRgba & 0xffffff;
    zofs = mZ_ofs;
    pStrip = DAT_004ecd3c;
    vflag = 0;
    dx = dy = 0.0f;
    for (pctr = 0; pctr < pnum; pctr++) {
        if (pctr == 0) {
            Set_spline_param(SPR->mSpl0, pVh->mpVtx[0]);
            pa0 = mCol[3];
            pa1 = (mCol[3] * (pnum - 1) + pVh->mAlpha) / pnum;
            ratio0 = 0.0f;
            ratio1 = 0.333f;
            sc = s0;
        } else if (pctr == pnum - 1) {
            Set_spline_param(SPR->mSpl0, pVh->mpVtx[pctr - 2]);
            pa0 = (mCol[3] * (pnum - pctr) + pVh->mAlpha * pctr) / pnum;
            pa1 = pVh->mAlpha;
            ratio0 = 0.666f;
            ratio1 = 1.0f;
            sc = s0 + 10.0f * ds * pctr;
        } else {
            Set_spline_param(SPR->mSpl0, pVh->mpVtx[pctr - 1]);
            pa0 = (mCol[3] * (pnum - pctr) + pVh->mAlpha * pctr) / pnum;
            pa1 = (mCol[3] * (pnum - (pctr + 1)) + pVh->mAlpha * (pctr + 1)) / pnum;
            ratio0 = 0.333f;
            ratio1 = 0.666f;
            sc = s0 + 10.0f * ds * pctr;
        }
        if (vflag == 0) {
            Get_spline_value(SPR->mV[0], SPR->mSpl0, ratio0);
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[0], SPR->mV[0], DAT_004d38b0, &SPR->mQ[0], zofs) == 0) {
                vflag = 0;
                continue;
            }
        } else {
            SPR->mQ[0] = SPR->mQ[1];
            Vu0CopyVector(SPR->mV[0], SPR->mV[1]);
            Vu0CopyVectorMoveW((float *)SPR->mSxyz[0], (float *)SPR->mSxyz[1]);
        }
        ratio0 += 0.0333f;
        Get_spline_value(SPR->mV[1], SPR->mSpl0, ratio0);
        if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[1], SPR->mV[1], DAT_004d38b0, &SPR->mQ[1], zofs) == 0) {
            vflag = 0;
            continue;
        }
        depth = SPR->mSxyz[0][2] > SPR->mSxyz[1][2] ? SPR->mSxyz[0][2] : SPR->mSxyz[1][2];
        pBase = (POLY_GT_ST *)pStrip;
        pBase->mTag0 = 0x80000000;
        pBase->mTag1 = 0x7800001c;
        pStrip = (STRIP_XYZ_RGB_ST *)(pBase + 1);
        sceVu0ApplyMatrix(SPR->mV[2], SPR->mMat, SPR->mV[0]);
        if (vflag == 0) {
            dx = SPR->mSxyz[1][0] - SPR->mSxyz[0][0];
            vflag = 1;
            dy = SPR->mSxyz[1][1] - SPR->mSxyz[0][1];
        }
        dist = sqrtf(dx * dx + dy * dy);
        if (dist == 0.0f) {
            oy = 0;
            ox = 0;
        } else {
            coef = 1.0f / (dist * SPR->mV[2][2]);
            ox = coef * (vsx * dy);
            oy = coef * (vsy * dx);
        }
        rgba = (rgba & 0xffffff) | (pa0 << 24);
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[0][0] - ox;
        pStrip->mY = SPR->mSxyz[0][1] + oy;
        pStrip->mZ = SPR->mSxyz[0][2];
        pStrip->mS = sc * SPR->mQ[0];
        pStrip->mT = t0 * SPR->mQ[0];
        pStrip->mQ = SPR->mQ[0];
        pStrip++;
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[0][0] + ox;
        pStrip->mY = SPR->mSxyz[0][1] - oy;
        pStrip->mZ = SPR->mSxyz[0][2];
        pStrip->mS = sc * SPR->mQ[0];
        pStrip->mT = t1 * SPR->mQ[0];
        pStrip->mQ = SPR->mQ[0];
        pStrip++;
        sceVu0ApplyMatrix(SPR->mV[3], SPR->mMat, SPR->mV[1]);
        if (dist == 0.0f) {
            oy = 0;
            ox = 0;
        } else {
            coef = 1.0f / (dist * SPR->mV[3][2]);
            ox = coef * (vsx * dy);
            oy = coef * (vsy * dx);
        }
        sc += ds;
        rgba = (rgba & 0xffffff) | ((pa0 * 9 + pa1) / 10 << 24);
        vctr = 2;
        vnum = 4;
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[1][0] - ox;
        pStrip->mY = SPR->mSxyz[1][1] + oy;
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->mS = sc * SPR->mQ[1];
        pStrip->mT = t0 * SPR->mQ[1];
        pStrip->mQ = SPR->mQ[1];
        pStrip++;
        pStrip->mRgba = rgba;
        pStrip->mX = SPR->mSxyz[1][0] + ox;
        pStrip->mY = SPR->mSxyz[1][1] - oy;
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->mS = sc * SPR->mQ[1];
        pStrip->mT = t1 * SPR->mQ[1];
        pStrip->mQ = SPR->mQ[1];
        pStrip++;
        while (vctr <= 10) {
            if (vctr < 10) {
                ratio0 += 0.0333f;
                rgba = (rgba & 0xffffff) | ((pa0 * (10 - vctr) + pa1 * vctr) / 10 << 24);
            } else {
                ratio0 = ratio1;
                rgba = (rgba & 0xffffff) | (pa1 << 24);
            }
            Vu0CopyVectorMoveW((float *)SPR->mSxyz[0], (float *)SPR->mSxyz[1]);
            Get_spline_value(SPR->mV[1], SPR->mSpl0, ratio0);
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[1], SPR->mV[1], DAT_004d38b0, &SPR->mQ[1], zofs) == 0) {
                vflag = 0;
                break;
            }
            if (depth < SPR->mSxyz[1][2]) {
                depth = SPR->mSxyz[1][2];
            }
            sceVu0ApplyMatrix(SPR->mV[3], SPR->mMat, SPR->mV[1]);
            dx = ((int)dx + (SPR->mSxyz[1][0] - SPR->mSxyz[0][0])) >> 1;
            dy = ((int)dy + (SPR->mSxyz[1][1] - SPR->mSxyz[0][1])) >> 1;
            dist = sqrtf(dx * dx + dy * dy);
            if (dist == 0.0f) {
                oy = 0;
                ox = 0;
            } else {
                coef = 1.0f / (dist * SPR->mV[3][2]);
                ox = coef * (vsx * dy);
                oy = coef * (vsy * dx);
            }
            pStrip->mRgba = rgba;
            pStrip->mX = SPR->mSxyz[1][0] - ox;
            sc += ds;
            vctr++;
            vnum += 2;
            pStrip->mY = SPR->mSxyz[1][1] + oy;
            pStrip->mZ = SPR->mSxyz[1][2];
            pStrip->mS = sc * SPR->mQ[1];
            pStrip->mT = t0 * SPR->mQ[1];
            pStrip->mQ = SPR->mQ[1];
            pStrip++;
            pStrip->mRgba = rgba;
            pStrip->mX = SPR->mSxyz[1][0] + ox;
            pStrip->mY = SPR->mSxyz[1][1] - oy;
            pStrip->mZ = SPR->mSxyz[1][2];
            pStrip->mS = sc * SPR->mQ[1];
            pStrip->mT = t1 * SPR->mQ[1];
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
    }
    DAT_004ecd3c = pStrip;
}

#endif
