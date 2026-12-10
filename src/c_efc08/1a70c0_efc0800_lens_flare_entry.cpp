// Recovered from c_efc08.cpp: efc0800_lens_flare_entry at 0x1a70c0, 988 bytes.
// group3 clean C

// Recovered from c_efc08.cpp: classEFC08::efc0800_lens_flare_entry at 0x1a70c0, 988 bytes.
// Lens flare: projects the sun position to the screen and gives up when it
// is off screen. Otherwise it queues 16 flare sprites along the line from
// the sun through the screen centre; each table entry gives the colour, the
// distance along the line (1/4096 units), the scale and the pattern, and the
// alpha is the effect alpha (at most 127) times a random 0.5-1.0.

#ifndef RECOVERED_EFC0800_LENS_FLARE_ENTRY_CPP
#define RECOVERED_EFC0800_LENS_FLARE_ENTRY_CPP

#include "include/vu0.h"

class classTEX_HANDLE;

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

struct UV {
    unsigned short u;
    unsigned short v;
};

struct XYZ {
    unsigned int xy;
    unsigned int z;
};

struct POLY_FT4_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;         // +0x8
    unsigned char _pad_c[3];
    unsigned char mFix;         // +0xf
    classTEX_HANDLE *mpTex;     // +0x10
    unsigned short mPix;        // +0x14
    unsigned short mClut;       // +0x16
    UV mUv0;                    // +0x18
    UV mUv1;                    // +0x1c
    XYZ mXyz0;                  // +0x20
    XYZ mXyz1;                  // +0x28
    UV mUv2;                    // +0x30
    UV mUv3;                    // +0x34
    XYZ mXyz2;                  // +0x38
    XYZ mXyz3;                  // +0x40
};

struct EFC08_DATA {
    unsigned int mRgba;         // +0x0
    int mDist;                  // +0x4
    unsigned short mScale;      // +0x8
    unsigned char mPat;         // +0xa
};

struct EFC_PAT_FRAME {
    unsigned char _pad_0[4];
    unsigned short mU;          // +0x4
    unsigned short mV;          // +0x6
    short mW;                   // +0x8
    short mH;                   // +0xa
};

struct EFC_PAT {
    unsigned int m0;
    unsigned int mFrame_ofs;    // +0x4
    unsigned int mSeq_ofs[1];   // +0x8
};

class classEFC08 {
public:
    unsigned char _pad_0[0x12];
    unsigned char mAbr;         // +0x12
    unsigned char mClut;        // +0x13
    classTEX_HANDLE *mpTex;     // +0x14
    EFC_PAT *mpPat;             // +0x18
    unsigned char _pad_1c[0x23 - 0x1c];
    unsigned char mA;           // +0x23
    unsigned char _pad_24[0x28 - 0x24];
    short mZ_ofs;               // +0x28
    void efc0800_lens_flare_entry(void);
};

extern float DAT_004e69c0[4];
extern unsigned char DAT_004e6991;
extern float DAT_004d38b0[4][4];
extern EFC08_DATA DAT_00436570[];
extern unsigned int DAT_0043c100[];
extern unsigned int DAT_004ec270;
extern POLY_FT4_UV *DAT_004ecd3c;
extern classPRIM_OT DAT_004f07f0;

int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, long);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define SPR_I ((int *)0x70000000)

void classEFC08::efc0800_lens_flare_entry(void)
{
    EFC08_DATA *ptbl;
    POLY_FT4_UV *pfp;
    int ctr;
    unsigned int pat_u0;
    unsigned int pat_v0;
    unsigned int pat_u1;
    unsigned int pat_v1;
    unsigned int pat_w;
    unsigned int pat_h;
    int depth;
    unsigned int rgba;
    unsigned char alpha;
    EFC_PAT *pPat;
    unsigned int *pSeq;

    sceVu0CopyVector((float *)0x70000000, DAT_004e69c0);
    if (!Vu0_rot_trans_pers_NClip_Zofs(SPR_I + 64, (float *)0x70000000, DAT_004d38b0, (float *)(SPR_I + 168), mZ_ofs)) {
        return;
    }
    depth = 1023;
    SPR_I[68] = SPR_I[69] = 0x8000;
    Vu0SubIntVector(SPR_I + 72, SPR_I + 64, SPR_I + 68);
    if ((unsigned int)(SPR_I[72] + 4800) >= 9600 || (unsigned int)(SPR_I[73] + 2400) >= 4800) {
        return;
    }
    mA = DAT_004e6991;
    if (mA > 127) {
        mA = 127;
    }
    ctr = 16;
    ptbl = DAT_00436570;
    while (ctr--) {
        SPR_I[76] = ((ptbl->mDist * SPR_I[72]) >> 12) + 0x8000L;
        SPR_I[77] = ((ptbl->mDist * SPR_I[73]) >> 12) + 0x8000L;
        pfp = DAT_004ecd3c;
        pfp->mTag = 0x80000000;
        pfp->mAttr = 0x44380154;
        pfp->mAttr |= *(unsigned char *)&DAT_0043c100[mAbr] << 11;
        pfp->mFix = DAT_0043c100[mAbr] >> 8;
        alpha = (mA * ((RAND_STEP() & 0x7fff) + 0x7fff + 2)) >> 16;
        rgba = ptbl->mRgba + (alpha << 24);
        pfp->mRgba = rgba;
        pPat = mpPat;
        pSeq = (unsigned int *)pPat + pPat->mSeq_ofs[ptbl->mPat];
        {
            EFC_PAT_FRAME *pFrm = (EFC_PAT_FRAME *)((unsigned int *)pPat + pPat->mFrame_ofs) + *(unsigned short *)pSeq;
            pat_w = (pFrm->mW * ptbl->mScale) >> 8;
            pat_h = (pFrm->mH * ptbl->mScale) >> 8;
            pat_u0 = pFrm->mU;
            pat_v0 = pFrm->mV;
            pat_u1 = pat_u0 + pFrm->mW;
            pat_v1 = pat_v0 + pFrm->mH;
        }

        pfp->mXyz0.xy = ((SPR_I[76] - (pat_w >> 1)) & 0xffff) | ((SPR_I[77] - (pat_h >> 2)) << 16);
        pfp->mXyz0.z = 0xfffff8;
        pfp->mXyz1.xy = ((SPR_I[76] + (pat_w >> 1)) & 0xffff) | ((SPR_I[77] - (pat_h >> 2)) << 16);
        pfp->mXyz1.z = 0xfffff8;
        pfp->mXyz2.xy = ((SPR_I[76] - (pat_w >> 1)) & 0xffff) | ((SPR_I[77] + (pat_h >> 2)) << 16);
        pfp->mXyz2.z = 0xfffff8;
        pfp->mXyz3.xy = ((SPR_I[76] + (pat_w >> 1)) & 0xffff) | ((SPR_I[77] + (pat_h >> 2)) << 16);
        pfp->mXyz3.z = 0xfffff8;
        *(unsigned int *)&pfp->mUv0 = pat_u0 | (pat_v0 << 16);
        *(unsigned int *)&pfp->mUv1 = pat_u1 | (pat_v0 << 16);
        *(unsigned int *)&pfp->mUv2 = pat_u0 | (pat_v1 << 16);
        *(unsigned int *)&pfp->mUv3 = pat_u1 | (pat_v1 << 16);
        pfp->mpTex = mpTex;
        pfp->mPix = 0;
        pfp->mClut = mClut;
        DAT_004f07f0.entry(pfp, 0);
        DAT_004ecd3c = pfp + 1;
        ptbl++;
    }
}

#endif
