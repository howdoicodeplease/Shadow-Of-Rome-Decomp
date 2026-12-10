// Recovered from c_effect_common.cpp: entry0f_extra_hemisphere at 0x1f1440, 2684 bytes.
// big10 clean C

#ifndef RECOVERED_ENTRY0F_EXTRA_HEMISPHERE_CPP
#define RECOVERED_ENTRY0F_EXTRA_HEMISPHERE_CPP

#include "include/vu0.h"

class classPRIM_OT;

struct EFC_EX_HEMISPHERE {
    unsigned char mType;            // +0x0
    unsigned char mColor_mode;      // +0x1
    unsigned char _pad_2[2];
    unsigned char mP_shift;         // +0x4
    unsigned char mL_shift;         // +0x5
    short mL_ang;                   // +0x6
    float mHeight;                  // +0x8
    float mRadius;                  // +0xc
    sceVu0FVECTOR mRot;             // +0x10
};

union WORD {
    unsigned int w;
    unsigned char b[4];
};

struct POLY_G3 {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba0;            // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    unsigned int mRgba1;            // +0x10
    unsigned int mRgba2;            // +0x14
    unsigned int mXy0;              // +0x18
    int mZ0;                        // +0x1c
    unsigned int mXy1;              // +0x20
    int mZ1;                        // +0x24
    unsigned int mXy2;              // +0x28
    int mZ2;                        // +0x2c
};

struct POLY_G {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned char _pad_8[7];
    unsigned char mAlpha;           // +0xf
};

struct STRIP_XYZ_RGB {
    short mX;                       // +0x0
    short mY;                       // +0x2
    int mZ;                         // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[4];
};

struct SPR_WORK {
    sceVu0FVECTOR mCenter;          // 0x70000000
    sceVu0FVECTOR mLocal;           // 0x70000010
    sceVu0FVECTOR mWorld;           // 0x70000020
    unsigned char _pad_30[0xd0];
    int mTop[4];                    // 0x70000100
    unsigned char _pad_110[0xf0];
    sceVu0FMATRIX mMat;             // 0x70000200
    unsigned char _pad_240[0x60];
    float mTop_q;                   // 0x700002a0
    unsigned char _pad_2a4[0x15c];
    int mSxyz[16][32][4];           // 0x70000400
    float mQ[16][32];               // 0x70002400
};
#define SPR ((SPR_WORK *)0x70000000)
#define SPR_IV(p, l) ((int *)((p) * 512 + (l) * 16 + 0x70000400))
#define SPR_Q(p, l) ((float *)((p) * 128 + (l) * 4 + 0x70002400))

class classEFFECT {
public:
    unsigned char _pad_0[18];
    unsigned char mAlpha_type;      // +0x12
    unsigned char _pad_13[13];
    unsigned char mR;               // +0x20
    unsigned char mG;               // +0x21
    unsigned char mB;               // +0x22
    unsigned char mA;               // +0x23
    unsigned char _pad_24[4];
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_EX_HEMISPHERE *mpData;      // +0x38
    unsigned char _pad_3c[0x14];
    sceVu0FVECTOR mPos;             // +0x50
    void entry0f_extra_hemisphere(void);
};

extern float DAT_004232f0[];
extern float DAT_004d38b0[4][4];
extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern void *DAT_004ecd3c;
extern "C" void Vu0_inter_vector_matrix(void *, float *, float *);
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

static inline void Efc_rtp(int pctr, int lctr, int zofs)
{
    SPR_IV(pctr, lctr)[3] = Vu0_rot_trans_pers_NClip_Zofs(SPR_IV(pctr, lctr), SPR->mWorld, DAT_004d38b0, SPR_Q(pctr, lctr), zofs);
}

void classEFFECT::entry0f_extra_hemisphere(void)
{
    EFC_EX_HEMISPHERE * pHead;
    unsigned int pctr;
    unsigned int pnum;
    unsigned int lctr;
    unsigned int lnum;
    unsigned int lnxt;
    unsigned int vnum;
    unsigned int rgba0;
    unsigned int rgba1;
    int pang;
    int lang;
    int pdeg;
    int ldeg;
    int depth;
    int * pIv0;
    int * pIv1;
    int * pIv2;
    int * pIv3;
    float radius;
    WORD word;
    POLY_G3 * pG3;
    POLY_G * pBase;
    STRIP_XYZ_RGB * pStrip;
    void * pPckt;

    pHead = mpData;
    SPR->mCenter[2] = 0.0f;
    SPR->mCenter[0] = 0.0f;
    SPR->mCenter[3] = 1.0f;
    SPR->mCenter[1] = 1.0f;
    Vu0_inter_vector_matrix(SPR->mMat, SPR->mCenter, pHead->mRot);
    sceVu0CopyVector(SPR->mCenter, mPos);
    pnum = 1 << pHead->mP_shift;
    lnum = 1 << pHead->mL_shift;
    pang = (pHead->mType & 7) << 7;
    pdeg = (1024 - pang) >> pHead->mP_shift;
    ldeg = 4096 >> pHead->mL_shift;
    SPR->mLocal[3] = 0.0f;
    for (pctr = 0; pctr < pnum; pctr++) {
        SPR->mLocal[1] = pHead->mHeight * SIN(pang);
        radius = pHead->mRadius * COS(pang);
        lang = pHead->mL_ang;
        for (lctr = 0; lctr < lnum; lctr++) {
            SPR->mLocal[0] = radius * SIN(lang);
            SPR->mLocal[2] = radius * COS(lang);
            sceVu0ApplyMatrix(SPR->mWorld, SPR->mMat, SPR->mLocal);
            Vu0AddVector(SPR->mWorld, SPR->mWorld, SPR->mCenter);
            Efc_rtp(pctr, lctr, mZ_ofs);
            lang += ldeg;
        }
        pang += pdeg;
    }
    SPR->mLocal[0] = 0.0f;
    SPR->mLocal[1] = pHead->mHeight;
    SPR->mLocal[2] = 0.0f;
    SPR->mLocal[3] = 0.0f;
    sceVu0ApplyMatrix(SPR->mWorld, SPR->mMat, SPR->mLocal);
    Vu0AddVector(SPR->mWorld, SPR->mWorld, SPR->mCenter);
    SPR->mTop[3] = Vu0_rot_trans_pers_NClip_Zofs(SPR->mTop, SPR->mWorld, DAT_004d38b0, &SPR->mTop_q, mZ_ofs);
    pPckt = DAT_004ecd3c;
    if (SPR->mTop[3]) {
        if (!pHead->mColor_mode) {
            rgba0 = (*(unsigned int *)&mR & 0xffffff) | ((mA * (pnum - 1)) >> pHead->mP_shift << 24);
        } else {
            word.b[0] = (mR * (pnum - 1)) >> pHead->mP_shift;
            word.b[1] = (mG * (pnum - 1)) >> pHead->mP_shift;
            word.b[2] = (mB * (pnum - 1)) >> pHead->mP_shift;
            word.b[3] = mA;
            rgba0 = word.w;
        }
        rgba1 = *(unsigned int *)&mR;
        pIv2 = SPR->mTop;
        for (lctr = 0; lctr < lnum; lctr++) {
            if (lctr == lnum - 1) {
                pIv0 = SPR_IV(pnum - 1, lctr);
                pIv1 = SPR_IV(pnum - 1, 0);
            } else {
                pIv0 = SPR_IV(pnum - 1, lctr);
                pIv1 = SPR_IV(pnum - 1, lctr + 1);
            }
            if (pIv0[3] && pIv1[3]) {
                pG3 = (POLY_G3 *)pPckt;
                pG3->mTag0 = 0x80000000;
                pG3->mTag1 = 0x4c28004b;
                pG3->mRgba0 = rgba0;
                pG3->mRgba1 = rgba0;
                pG3->mRgba2 = rgba1;
                pG3->mXy0 = (unsigned short)pIv0[0] | (pIv0[1] << 16);
                pG3->mZ0 = pIv0[2];
                pG3->mXy1 = (unsigned short)pIv1[0] | (pIv1[1] << 16);
                pG3->mZ1 = pIv1[2];
                pG3->mXy2 = (unsigned short)pIv2[0] | (pIv2[1] << 16);
                pG3->mZ2 = pIv2[2];
                pG3->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
                pG3->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
                depth = pIv0[2] > pIv1[2] ? pIv0[2] : pIv1[2];
                if (depth < pIv2[2]) {
                    depth = pIv2[2];
                }
                entry((classPRIM_OT *)&DAT_004f07f0, pG3, depth >> 14);
                pPckt = pG3 + 1;
            }
        }
    }
    for (lctr = 0; lctr < lnum; lctr++) {
        if (lctr == lnum - 1) {
            lnxt = 0;
        } else {
            lnxt = lctr + 1;
        }
        for (pctr = 0; pctr < pnum - 1; pctr++) {
            pIv0 = SPR_IV(pctr, lctr);
            pIv1 = SPR_IV(pctr, lnxt);
            pIv2 = SPR_IV(pctr + 1, lctr);
            pIv3 = SPR_IV(pctr + 1, lnxt);
            if (pIv0[3] && pIv1[3] && pIv2[3] && pIv3[3]) {
                break;
            }
        }
        if (pctr == pnum - 1) {
            continue;
        }
        pBase = (POLY_G *)pPckt;
        pBase->mTag0 = 0x80000000;
        pBase->mTag1 = 0x7000000c;
        pStrip = (STRIP_XYZ_RGB *)(pBase + 1);
        if (!pHead->mColor_mode) {
            rgba0 = (*(unsigned int *)&mR & 0xffffff) | ((mA * pctr) >> pHead->mP_shift << 24);
            rgba1 = (*(unsigned int *)&mR & 0xffffff) | ((mA * (pctr + 1)) >> pHead->mP_shift << 24);
        } else {
            word.b[0] = (mR * pctr) >> pHead->mP_shift;
            word.b[1] = (mG * pctr) >> pHead->mP_shift;
            word.b[2] = (mB * pctr) >> pHead->mP_shift;
            word.b[3] = mA;
            rgba0 = word.w;
            word.b[0] = (mR * (pctr + 1)) >> pHead->mP_shift;
            word.b[1] = (mG * (pctr + 1)) >> pHead->mP_shift;
            word.b[2] = (mB * (pctr + 1)) >> pHead->mP_shift;
            rgba1 = word.w;
        }
        vnum = 4;
        pStrip->mX = pIv0[0];
        pStrip->mY = pIv0[1];
        pStrip->mZ = pIv0[2];
        pStrip->mRgba = rgba0;
        pStrip++;
        pStrip->mX = pIv1[0];
        pStrip->mY = pIv1[1];
        pStrip->mZ = pIv1[2];
        pStrip->mRgba = rgba0;
        pStrip++;
        pStrip->mX = pIv2[0];
        pStrip->mY = pIv2[1];
        pStrip->mZ = pIv2[2];
        pStrip->mRgba = rgba1;
        pStrip++;
        pStrip->mX = pIv3[0];
        pStrip->mY = pIv3[1];
        pStrip->mZ = pIv3[2];
        pStrip->mRgba = rgba1;
        pStrip++;
        depth = pIv0[2] > pIv1[2] ? pIv0[2] : pIv1[2];
        if (depth < pIv2[2]) {
            depth = pIv2[2];
        }
        if (depth < pIv3[2]) {
            depth = pIv3[2];
        }
        for (pctr += 2; pctr < pnum; pctr++) {
            pIv0 = SPR_IV(pctr, lctr);
            pIv1 = SPR_IV(pctr, lnxt);
            if (!pIv0[3] || !pIv1[3]) {
                break;
            }
            if (!pHead->mColor_mode) {
                rgba0 = (*(unsigned int *)&mR & 0xffffff) | ((mA * pctr) >> pHead->mP_shift << 24);
            } else {
                word.b[0] = (mR * pctr) >> pHead->mP_shift;
                word.b[1] = (mG * pctr) >> pHead->mP_shift;
                word.b[2] = (mB * pctr) >> pHead->mP_shift;
                word.b[3] = mA;
                rgba0 = word.w;
            }
            vnum += 2;
            pStrip->mX = pIv0[0];
            pStrip->mY = pIv0[1];
            pStrip->mZ = pIv0[2];
            pStrip->mRgba = rgba0;
            pStrip++;
            pStrip->mX = pIv1[0];
            pStrip->mY = pIv1[1];
            pStrip->mZ = pIv1[2];
            pStrip->mRgba = rgba0;
            pStrip++;
            if (depth < pIv0[2]) {
                depth = pIv0[2];
            }
            if (depth < pIv1[2]) {
                depth = pIv1[2];
            }
        }
        pBase->mTag0 = 0x80000000;
        pBase->mTag1 = (vnum << 19) | 0x7000004c;
        pBase->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
        pBase->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
        entry((classPRIM_OT *)&DAT_004f07f0, pBase, depth >> 14);
        pPckt = pStrip;
    }
    DAT_004ecd3c = pPckt;
}

#endif
