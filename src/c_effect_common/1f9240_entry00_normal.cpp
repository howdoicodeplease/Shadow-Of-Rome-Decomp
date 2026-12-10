// Recovered from c_effect_common.cpp: entry00_normal at 0x1f9240, 456 bytes.

#ifndef RECOVERED_ENTRY00_NORMAL_CPP
#define RECOVERED_ENTRY00_NORMAL_CPP

// Recovered classEFFECT::entry00_normal at 0x1f9240, 456 bytes.
// Draws an unrotated sprite effect (same as entry01_rotate with a different GS tag). When distance culling is on (status bit
// 0x400), skips the sprite if it is farther in XZ from the camera point than
// the cull radius. Otherwise projects the position, fills a 56-byte sprite
// packet (colour, UVs from the current pattern, size and angle, screen
// position and depth, alpha mode and texture) and adds it to the order table.

#include "include/vu0.h"

class classPRIM_OT;
class classTEX_HANDLE;

struct EFC_PAT {
    unsigned int mUv0;              // +0x0
    unsigned int mUv1;              // +0x4
    unsigned int mUv2;              // +0x8
};

struct SPRT_EX_UV {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    classTEX_HANDLE *mpTex_handle;  // +0x10
    short mFlag;                    // +0x14
    unsigned short mClut_no;        // +0x16
    unsigned int mUv1;              // +0x18
    unsigned int mUv2;              // +0x1c
    unsigned int mUv0;              // +0x20
    unsigned int mSize;             // +0x24
    int mSx;                        // +0x28
    int mSy;                        // +0x2c
    int mSz;                        // +0x30
    float mQ;                       // +0x34
};

struct SPR_WORK {
    unsigned char _pad_0[0x100];
    int mSxyz[4];                   // 0x70000100
    unsigned char _pad_110[0x190];
    float mQ;                       // 0x700002a0
    unsigned char _pad_2a4[0xdc];
    float mCam_x;                   // 0x70000380
    float mCam_y;                   // 0x70000384
    float mCam_z;                   // 0x70000388
    float mCam_w;                   // 0x7000038c
    float mClip_dist;               // 0x70000390
};
#define SPR ((SPR_WORK *)0x70000000)

class classEFFECT {
public:
    unsigned char _pad_0[16];
    unsigned short mStatus;         // +0x10
    unsigned char mAlpha_type;      // +0x12
    unsigned char mClut_no;         // +0x13
    classTEX_HANDLE *mpTex_handle;  // +0x14
    unsigned int *mpEfd;            // +0x18
    unsigned int *mpSeq;            // +0x1c
    unsigned int mRgba;             // +0x20
    unsigned int mRadius_angle;     // +0x24
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0x26];
    float mPos_x;                   // +0x50
    float mPos_y;                   // +0x54
    float mPos_z;                   // +0x58
    void entry00_normal(void);
};

extern unsigned int DAT_0043c100[] __attribute__((section(".data")));
extern int DAT_004f07f0 __attribute__((section(".data")));
extern float DAT_004d38b0[4][4] __attribute__((section(".data")));
extern SPRT_EX_UV *DAT_004ecd3c __attribute__((section(".data")));
extern "C" int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

static inline int Efc_clip_check(float x, float z)
{
    return SPR->mClip_dist < (x - SPR->mCam_x) * (x - SPR->mCam_x) + (z - SPR->mCam_z) * (z - SPR->mCam_z);
}

void classEFFECT::entry00_normal(void)
{
    EFC_PAT *pPat;
    SPRT_EX_UV *pSprt;

    pPat = &((EFC_PAT *)(mpEfd + mpEfd[1]))[*(unsigned short *)mpSeq];
    if (mStatus & 0x400) {
        if (Efc_clip_check(mPos_x, mPos_z)) {
            return;
        }
    }
    if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz, &mPos_x, DAT_004d38b0, &SPR->mQ, mZ_ofs) == 0) {
        return;
    }
    pSprt = DAT_004ecd3c;
    pSprt->mTag0 = 0x80000000;
    pSprt->mTag1 = 0x24380156;
    pSprt->mRgba = mRgba;
    pSprt->mUv1 = pPat->mUv1;
    pSprt->mUv2 = pPat->mUv2;
    pSprt->mUv0 = pPat->mUv0;
    pSprt->mSize = mRadius_angle;
    pSprt->mSx = SPR->mSxyz[0];
    pSprt->mSy = SPR->mSxyz[1];
    pSprt->mSz = SPR->mSxyz[2];
    pSprt->mQ = SPR->mQ;
    pSprt->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
    pSprt->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
    pSprt->mpTex_handle = mpTex_handle;
    pSprt->mFlag = 0;
    pSprt->mClut_no = mClut_no;
    entry((classPRIM_OT *)&DAT_004f07f0, pSprt, SPR->mSxyz[2] >> 14);
    DAT_004ecd3c = pSprt + 1;
}

#endif
