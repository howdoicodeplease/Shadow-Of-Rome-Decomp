// Recovered from c_effect_common.cpp: entry02_polygon at 0x1f88c0, 1968 bytes.

// classEFFECT::entry02_polygon at 0x1f88c0, 1968 bytes.
// Draws a flat textured quad effect. When distance culling is on (status
// bit 0x400) the effect is skipped if it is farther in XZ from the camera
// point than the cull radius. The four corners come from the effect's own
// vertex list (status bit 0x40) or from a square of the effect's radius
// turned by its angle around its position. Each corner is projected and must
// stay on screen. A textured quad packet (UVs from the current pattern) is
// then filled and added to the order table at the nearest (status bit
// 0x100) or farthest corner depth.

#ifndef RECOVERED_ENTRY02_POLYGON_CPP
#define RECOVERED_ENTRY02_POLYGON_CPP

#include "include/vu0.h"

class classPRIM_OT;

struct EFC_TEX {
    unsigned char _pad_0[0xb];
    unsigned char mW;               // +0xb
    unsigned char mH;               // +0xc
};

struct EFC_PAT {
    unsigned char _pad_0[4];
    unsigned short mU;              // +0x4
    unsigned short mV;              // +0x6
    short mW;                       // +0x8
    short mH;                       // +0xa
};

struct POLY_FT4_ST {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    EFC_TEX *mpTex_handle;          // +0x10
    short mFlag;                    // +0x14
    unsigned short mClut_no;        // +0x16
    float mS0;                      // +0x18
    float mT0;                      // +0x1c
    float mQ0;                      // +0x20
    float mQ1;                      // +0x24
    unsigned int mXy0;              // +0x28
    int mZ0;                        // +0x2c
    float mS1;                      // +0x30
    float mT1;                      // +0x34
    unsigned int mXy1;              // +0x38
    int mZ1;                        // +0x3c
    float mS2;                      // +0x40
    float mT2;                      // +0x44
    float mQ2;                      // +0x48
    float mQ3;                      // +0x4c
    unsigned int mXy2;              // +0x50
    int mZ2;                        // +0x54
    float mS3;                      // +0x58
    float mT3;                      // +0x5c
    unsigned int mXy3;              // +0x60
    int mZ3;                        // +0x64
};

struct SPR_WORK {
    float mV[5][4];                 // 0x70000000
    unsigned char _pad_50[0xb0];
    int mSxyz[5][4];                // 0x70000100
    unsigned char _pad_150[0x150];
    float mQ[5];                    // 0x700002a0
    unsigned char _pad_2b4[0xcc];
    float mCam_x;                   // 0x70000380
    float mCam_y;                   // 0x70000384
    float mCam_z;                   // 0x70000388
    float mCam_w;                   // 0x7000038c
    float mClip_dist;               // 0x70000390
};
#define SPR ((SPR_WORK *)0x70000000)
#define SPR_V(i) ((float *)(0x70000000 + (i) * 16))
#define SPR_SXYZ(i) ((int *)(0x70000100 + (i) * 16))
#define SPR_Q(i) ((float *)(0x700002a0 + (i) * 4))

class classEFFECT {
public:
    unsigned char _pad_0[16];
    unsigned short mStatus;         // +0x10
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
    sceVu0FVECTOR *mpData;          // +0x38
    unsigned char _pad_3c[0xe];
    short mDir_y;                   // +0x4a
    unsigned char _pad_4c[4];
    float mPos_x;                   // +0x50
    float mPos_y;                   // +0x54
    float mPos_z;                   // +0x58
    void entry02_polygon(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern float DAT_004232f0[];
extern POLY_FT4_ST *DAT_004ecd3c;
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

static inline int Efc_clip_check(classEFFECT *pEfc)
{
    return SPR->mClip_dist < (pEfc->mPos_x - SPR->mCam_x) * (pEfc->mPos_x - SPR->mCam_x) + (pEfc->mPos_z - SPR->mCam_z) * (pEfc->mPos_z - SPR->mCam_z) ? 1 : 0;
}

static inline float Sin(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float Cos(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

static inline float Tex_w_rate(EFC_TEX *pTex)
{
    return 1.0f / (float)(1 << (pTex->mW + 4));
}

static inline float Tex_h_rate(EFC_TEX *pTex)
{
    return 1.0f / (float)(1 << (pTex->mH + 4));
}

void classEFFECT::entry02_polygon(void)
{
    int ctr;
    int depth;
    float ox;
    float oz;
    float coef;
    float s0;
    float s1;
    float t0;
    float t1;
    POLY_FT4_ST *pFt4;
    EFC_PAT *pPat;

    if (mStatus & 0x400) {
        if (Efc_clip_check(this)) {
            return;
        }
    }
    sceVu0CopyVector(SPR->mV[4], &mPos_x);
    if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[4], SPR->mV[4], DAT_004d38b0, &SPR->mQ[4], mZ_ofs) == 0) {
        return;
    }
    if (mStatus & 0x40) {
        for (ctr = 0; ctr < 4; ctr++) {
            Vu0CopyVectorMove(SPR_V(ctr), mpData[ctr]);
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR_SXYZ(ctr), SPR_V(ctr), DAT_004d38b0, SPR_Q(ctr), mZ_ofs) == 0) {
                return;
            }
            if ((SPR_SXYZ(ctr)[0] | SPR_SXYZ(ctr)[1]) & 0xffff0000) {
                return;
            }
        }
    } else {
        ox = 0.0883875f * ((float)(unsigned int)mRadius * Sin(mDir_y + mAngle));
        oz = 0.0883875f * ((float)(unsigned int)mRadius * Cos(mDir_y + mAngle));
        SPR->mV[0][0] = SPR->mV[4][0] + ox;
        SPR->mV[0][2] = SPR->mV[4][2] + oz;
        SPR->mV[1][0] = SPR->mV[4][0] + oz;
        SPR->mV[1][2] = SPR->mV[4][2] - ox;
        SPR->mV[2][0] = SPR->mV[4][0] - oz;
        SPR->mV[2][2] = SPR->mV[4][2] + ox;
        SPR->mV[3][0] = SPR->mV[4][0] - ox;
        SPR->mV[3][2] = SPR->mV[4][2] - oz;
        for (ctr = 0; ctr < 4; ctr++) {
            SPR_V(ctr)[1] = SPR->mV[4][1];
            SPR_V(ctr)[3] = 1.0f;
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR_SXYZ(ctr), SPR_V(ctr), DAT_004d38b0, SPR_Q(ctr), mZ_ofs) == 0) {
                return;
            }
            if ((SPR_SXYZ(ctr)[0] | SPR_SXYZ(ctr)[1]) & 0xffff0000) {
                return;
            }
        }
    }
    pPat = &((EFC_PAT *)(mpEfd + mpEfd[1]))[*mpSeq];
    coef = Tex_w_rate(mpTex_handle);
    s0 = (float)(unsigned int)pPat->mU * coef;
    s1 = coef * (float)(pPat->mU + pPat->mW);
    coef = Tex_h_rate(mpTex_handle);
    t0 = (float)(unsigned int)pPat->mV * coef;
    t1 = coef * (float)(pPat->mV + pPat->mH);
    pFt4 = DAT_004ecd3c;
    pFt4->mTag0 = 0x80000000;
    pFt4->mTag1 = 0x3c400054;
    pFt4->mRgba = mRgba;
    pFt4->mXy0 = (unsigned short)SPR->mSxyz[0][0] | (SPR->mSxyz[0][1] << 16);
    pFt4->mZ0 = SPR->mSxyz[0][2];
    pFt4->mXy1 = (unsigned short)SPR->mSxyz[1][0] | (SPR->mSxyz[1][1] << 16);
    pFt4->mZ1 = SPR->mSxyz[1][2];
    pFt4->mXy2 = (unsigned short)SPR->mSxyz[2][0] | (SPR->mSxyz[2][1] << 16);
    pFt4->mZ2 = SPR->mSxyz[2][2];
    pFt4->mXy3 = (unsigned short)SPR->mSxyz[3][0] | (SPR->mSxyz[3][1] << 16);
    pFt4->mZ3 = SPR->mSxyz[3][2];
    pFt4->mS0 = s0 * SPR->mQ[0];
    pFt4->mT0 = t0 * SPR->mQ[0];
    pFt4->mQ0 = SPR->mQ[0];
    pFt4->mS1 = s1 * SPR->mQ[1];
    pFt4->mT1 = t0 * SPR->mQ[1];
    pFt4->mQ1 = SPR->mQ[1];
    pFt4->mS2 = s0 * SPR->mQ[2];
    pFt4->mT2 = t1 * SPR->mQ[2];
    pFt4->mQ2 = SPR->mQ[2];
    pFt4->mS3 = s1 * SPR->mQ[3];
    pFt4->mT3 = t1 * SPR->mQ[3];
    pFt4->mQ3 = SPR->mQ[3];
    pFt4->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
    pFt4->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
    pFt4->mpTex_handle = mpTex_handle;
    pFt4->mFlag = 0;
    pFt4->mClut_no = mClut_no;
    if (mStatus & 0x100) {
        depth = SPR->mSxyz[0][2] < SPR->mSxyz[1][2] ? SPR->mSxyz[0][2] : SPR->mSxyz[1][2];
        if (SPR->mSxyz[2][2] < depth) {
            depth = SPR->mSxyz[2][2];
        }
        if (SPR->mSxyz[3][2] < depth) {
            depth = SPR->mSxyz[3][2];
        }
    } else {
        depth = SPR->mSxyz[0][2] > SPR->mSxyz[1][2] ? SPR->mSxyz[0][2] : SPR->mSxyz[1][2];
        if (depth < SPR->mSxyz[2][2]) {
            depth = SPR->mSxyz[2][2];
        }
        if (depth < SPR->mSxyz[3][2]) {
            depth = SPR->mSxyz[3][2];
        }
    }
    entry((classPRIM_OT *)&DAT_004f07f0, pFt4, depth >> 14);
    DAT_004ecd3c = pFt4 + 1;
}

#endif
