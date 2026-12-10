// Recovered from c_prim.cpp: draw_tag_make at 0x133960, 16104 bytes.

#ifndef RECOVERED_DRAW_TAG_MAKE_CPP
#define RECOVERED_DRAW_TAG_MAKE_CPP

// draw_tag_make at 0x133960, 16104 bytes.
#include "include/vu0.h"

union QWORD {
    unsigned long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
} __attribute__((aligned(16)));

class classTEX_HANDLE;

class classPRIM_OT {
public:
    unsigned char _pad_0[8];
    unsigned int *mpC_ot; // +0x8
    QWORD * draw_tag_make(QWORD * pBuff, QWORD * pBuff_end);
};

struct PRIM_BASE {
    unsigned int mTag;      // +0x0
    unsigned int mAttr;     // +0x4
    unsigned int mRgba;     // +0x8
    unsigned char _pad_c[3];
    unsigned char mFix;     // +0xf
};

struct REG {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned long mData;    // +0x8
};

struct DMA_SEND {
    unsigned int mTag;
    unsigned int mAttr;
    QWORD *mpAdr;           // +0x8
    QWORD *mpTag;           // +0xc
};

struct VIF_SEND {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mAdr;      // +0x8
};

struct POINT {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    unsigned long mXyz0;    // +0x10
};

struct TILE {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    unsigned long mXyz0;    // +0x10
    unsigned long mXyz1;    // +0x18
};

struct TILE_WH {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    unsigned long mXyz0;    // +0x10
    unsigned short mW;      // +0x18
    unsigned short mH;      // +0x1a
};

struct SPRT_ST {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned long mSt0;     // +0x18
    unsigned long mXyz0;    // +0x20
    unsigned long mSt1;     // +0x28
    unsigned short mW;      // +0x30
    unsigned short mH;      // +0x32
};

struct SPRT_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned int mUv0;      // +0x18
    unsigned int mUv1;      // +0x1c
    unsigned long mXyz0;    // +0x20
    unsigned short mW;      // +0x28
    unsigned short mH;      // +0x2a
};

struct SPRT_EX_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    short mU;               // +0x18
    short mV;               // +0x1a
    unsigned short mW;      // +0x1c
    unsigned short mH;      // +0x1e
    short mOx;              // +0x20
    short mOy;              // +0x22
    unsigned short mScale;  // +0x24
    unsigned short mFlag;   // +0x26
    int mX;                 // +0x28
    int mY;                 // +0x2c
    unsigned int mZ;        // +0x30
    float mDivw;            // +0x34
};


struct POLY_F3 {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    unsigned long mXyz0;    // +0x10
    unsigned long mXyz1;    // +0x18
    unsigned long mXyz2;    // +0x20
    unsigned long mXyz3;    // +0x28
};

struct POLY_FT4_ST {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned long mSt0;     // +0x18
    float mQ0;              // +0x20
    float mQ1;              // +0x24
    unsigned long mXyz0;    // +0x28
    unsigned long mSt1;     // +0x30
    unsigned long mXyz1;    // +0x38
    unsigned long mSt2;     // +0x40
    float mQ2;              // +0x48
    float mQ3;              // +0x4c
    unsigned long mXyz2;    // +0x50
    unsigned long mSt3;     // +0x58
    unsigned long mXyz3;    // +0x60
};

struct POLY_FT4_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned int mUv0;      // +0x18
    unsigned int mUv1;      // +0x1c
    unsigned long mXyz0;    // +0x20
    unsigned long mXyz1;    // +0x28
    unsigned int mUv2;      // +0x30
    unsigned int mUv3;      // +0x34
    unsigned long mXyz2;    // +0x38
    unsigned long mXyz3;    // +0x40
};

struct POLY_GT4_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned int mRgba0;    // +0x18
    unsigned int mUv0;      // +0x1c
    unsigned long mXyz0;    // +0x20
    unsigned int mRgba1;    // +0x28
    unsigned int mUv1;      // +0x2c
    unsigned long mXyz1;    // +0x30
    unsigned int mRgba2;    // +0x38
    unsigned int mUv2;      // +0x3c
    unsigned long mXyz2;    // +0x40
    unsigned int mRgba3;    // +0x48
    unsigned int mUv3;      // +0x4c
    unsigned long mXyz3;    // +0x50
};

struct LINE_G2 {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int _pad_8[2];
    unsigned long mXyz0;    // +0x10
    unsigned long mXyz1;    // +0x18
    unsigned int mRgba0;    // +0x20
    unsigned int mRgba1;    // +0x24
};

struct POLY_G3 {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba0;    // +0x8
    unsigned int _pad_c;
    unsigned int mRgba1;    // +0x10
    unsigned int mRgba2;    // +0x14
    unsigned long mXyz0;    // +0x18
    unsigned long mXyz1;    // +0x20
    unsigned long mXyz2;    // +0x28
};

struct POLY_G4 {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int _pad_8[2];
    unsigned int mRgba0;    // +0x10
    unsigned int mRgba1;    // +0x14
    unsigned long mXyz0;    // +0x18
    unsigned long mXyz1;    // +0x20
    unsigned int mRgba2;    // +0x28
    unsigned int mRgba3;    // +0x2c
    unsigned long mXyz2;    // +0x30
    unsigned long mXyz3;    // +0x38
};

struct PRIM_BASE_FT {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
};

struct STRIP_XYZ { unsigned long mXyz; };
struct STRIP_XYZ_RGB { unsigned long mXyz; unsigned int mRgba; unsigned int _pad_c; };
struct STRIP_XYZ_UV { unsigned long mXyz; unsigned int _pad_8; unsigned int mUv; };
struct STRIP_XYZ_ST { unsigned long mXyz; unsigned int _pad_8; unsigned int mQ; unsigned long mSt; };
struct STRIP_XYZ_RGB_UV { unsigned long mXyz; unsigned int mRgba; unsigned int mUv; };
struct STRIP_XYZ_RGB_ST { unsigned long mXyz; unsigned long mRgbaq; unsigned long mSt; };
typedef unsigned long DWORD;

struct SPRT_EX_R_UV {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned short mU;      // +0x18
    unsigned short mV;      // +0x1a
    unsigned short mW;      // +0x1c
    unsigned short mH;      // +0x1e
    short mOx;              // +0x20
    short mOy;              // +0x22
    unsigned short mScale;  // +0x24
    unsigned short mRot;    // +0x26
    int mX;                 // +0x28
    int mY;                 // +0x2c
    unsigned int mZ;        // +0x30
    float mDivw;            // +0x34
};

struct SPRT_EX_UV_OFFSET {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    short mU;               // +0x18
    short mV;               // +0x1a
    unsigned short mW;      // +0x1c
    unsigned short mH;      // +0x1e
    short mOx;              // +0x20
    short mOy;              // +0x22
    unsigned short mScale;  // +0x24
    unsigned short mFlag;   // +0x26
    int mX;                 // +0x28
    int mY;                 // +0x2c
    unsigned int mZ;        // +0x30
    float mDivw;            // +0x34
    short mOfs[4][2];       // +0x38
};

struct SPRT_EX_R_UV_OFFSET {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    short mU;               // +0x18
    short mV;               // +0x1a
    unsigned short mW;      // +0x1c
    unsigned short mH;      // +0x1e
    short mOx;              // +0x20
    short mOy;              // +0x22
    unsigned short mScale;  // +0x24
    unsigned short mRot;    // +0x26
    int mX;                 // +0x28
    int mY;                 // +0x2c
    unsigned int mZ;        // +0x30
    float mDivw;            // +0x34
    short mOfs[4][2];       // +0x38
};

struct POLY_FT4_ST_OFFSET {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned int mRgba;     // +0x8
    unsigned int _pad_c;
    classTEX_HANDLE *mpTex; // +0x10
    unsigned short mPix;    // +0x14
    unsigned short mClut;   // +0x16
    unsigned long mSt0;     // +0x18
    float mQ0;              // +0x20
    float mQ1;              // +0x24
    unsigned long mXyz0;   // +0x28
    unsigned long mSt1;     // +0x30
    unsigned long mXyz1;   // +0x38
    unsigned long mSt2;     // +0x40
    float mQ2;              // +0x48
    float mQ3;              // +0x4c
    unsigned long mXyz2;   // +0x50
    unsigned long mSt3;     // +0x58
    unsigned long mXyz3;   // +0x60
    short mOfs[4][2];       // +0x68
};

extern unsigned long *DAT_004ec27c;

#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((unsigned long)(scax0) | ((unsigned long)(scax1) << 16) | \
     ((unsigned long)(scay0) << 32) | ((unsigned long)(scay1) << 48))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((unsigned long)(wms) | ((unsigned long)(wmt) << 2) | \
     ((unsigned long)(minu) << 4) | ((unsigned long)(maxu) << 14) | \
     ((unsigned long)(minv) << 24) | ((unsigned long)(maxv) << 34))

#define SPR_MATRIX ((float (*)[4])0x70001ec0)
#define SPR_FVEC_OUT ((float *)0x70001f60)
#define SPR_FVEC_IN ((float *)0x70001f70)
#define SPR_IVEC ((int *)0x70001ff0)

typedef QWORD *(*DRAW_FUNC)(unsigned int *, QWORD *);

extern float DAT_004b1ba8 __attribute__((section(".sdata")));
extern float DAT_004c8b7c;
extern unsigned int DAT_004e4810;
extern DRAW_FUNC DAT_00427490[];

extern "C" void Dma_tag_packing(QWORD *, QWORD *, QWORD *);
extern "C" unsigned long get_tex0(classTEX_HANDLE *, unsigned int, unsigned int);
extern "C" void Vu0_make_matrix_Z(void *, short);


static inline int scale_calc(unsigned short sc, float divw)
{
    float f0 = DAT_004b1ba8;
    return (int)(divw * (f0 * Vu0IntToFloat(sc)));
}

#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg)     ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) |      ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))
#define GIF_TAG(nreg, nloop) SCE_GIF_SET_TAG(nloop, 1, 0, 0, 0, nreg)

QWORD * classPRIM_OT::draw_tag_make(QWORD * pBuff, QWORD * pBuff_end)
{
    QWORD * pMem;
    QWORD * pMem_head;
    QWORD * pMem_chain;
    unsigned int * pOt;
    unsigned int Tag;
    unsigned int Attr;
    int Size;

    pBuff_end -= 5;
    pOt = mpC_ot;
    DAT_004b1ba8 = 12.8f * Vu0IntToFloat((int)DAT_004c8b7c);
    pMem_head = pBuff;
    pMem_chain = pMem_head;
    pMem = pMem_head + 1;
    for (;;) {
        Tag = *pOt;
        Size = ((int)pBuff_end - (int)pMem) >> 4;
        if ((int)Tag < 0) {
            Attr = pOt[1];
            if (Size < (int)((Attr / 0x80000) & 0x7f)) break;
            if (Attr & 0x60) {
                unsigned int Abe_flg = Attr & 0x40;
                unsigned int Fge_flg = Attr & 0x20;
                if (Abe_flg && Fge_flg) {
                    pMem->I64[0] = GIF_TAG(1, 2);
                } else {
                    pMem->I64[0] = GIF_TAG(1, 1);
                }
                pMem->I16[4] = 14;
                pMem++;
                if (Abe_flg) {
                    pMem->I64[0] = ((unsigned long)((PRIM_BASE *)pOt)->mFix << 32) | ((Attr >> 11) & 0xff);
                    pMem->I16[4] = ((Attr >> 9) & 1) | 0x42;
                    pMem++;
                }
                if (Fge_flg) {
                    pMem->I32[0] = DAT_004e4810;
                    pMem->I16[4] = 61;
                    pMem++;
                }
            }
            switch (Attr >> 26) {
            case 1: {
                REG *pP = (REG *)pOt;
                pMem[0].I64[0] = GIF_TAG(1, 1);
                pMem[0].I16[4] = 14;
                pMem[1].I64[0] = pP->mData;
                pMem[1].I64[1] = Attr & 0x7ff;
                pMem += 2;
                break;
            }
            case 2: {
                DMA_SEND *pP = (DMA_SEND *)pOt;
                QWORD *pQ = pP->mpTag;
                Dma_tag_packing(pMem, pMem_head, pP->mpAdr);
                pQ->I64[0] = (((unsigned long)(unsigned int)pMem & 0xfffffff) << 32) | 0x20000000;
                pMem_head = pMem;
                pMem++;
                break;
            }
            case 3: {
                VIF_SEND *pP = (VIF_SEND *)pOt;
                int Length = ((int)pMem - (int)pMem_chain) / 16 - 1;
                pMem->I64[0] = (long)Length | 0x50000000 | (((unsigned long)pP->mAdr & 0xfffffff) << 32);
                pMem->I32[2] = 0;
                if (Length) {
                    pMem->I32[3] = Length | 0x51000000;
                } else {
                    pMem->I32[3] = 0;
                }
                pMem_chain = pMem;
                pMem++;
                break;
            }
            case 4: {
                POINT *pP = (POINT *)pOt;
                unsigned long d0;
                unsigned int w0;
                w0 = pP->mRgba;
                d0 = pP->mXyz0;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 3);
                pMem[0].I16[4] = 0x410;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem += 3;
                break;
            }
            case 5:
            case 11: {
                TILE *pP = (TILE *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned long d3;
                unsigned int w0;
                unsigned int w1;
                d0 = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 4);
                w0 = 0x4410;
                d1 = Attr & 0x7ff;
                w1 = pP->mRgba;
                d2 = pP->mXyz0;
                d3 = pP->mXyz1;
                pMem[0].I64[0] = d0;
                pMem[0].I16[4] = w0;
                pMem[1].I64[0] = d1;
                pMem[1].I32[2] = w1;
                pMem[2].I64[0] = d2;
                pMem[2].I64[1] = d3;
                pMem += 3;
                break;
            }
            case 6: {
                TILE_WH *pP = (TILE_WH *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                d0 = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 4);
                w0 = 0x4410;
                d1 = Attr & 0x7ff;
                w1 = pP->mRgba;
                pMem[0].I64[0] = d0;
                pMem[0].I16[4] = w0;
                pMem[1].I64[0] = d1;
                pMem[1].I32[2] = w1;
                d0 = pP->mXyz0;
                w0 = (int)d0;
                w1 = pP->mW + (pP->mH << 15);
                pMem[2].I64[0] = d0;
                pMem[2].I64[1] = d0;
                pMem[2].I32[2] = w0 + w1;
                pMem += 3;
                break;
            }
            case 7: {
                SPRT_ST *pP = (SPRT_ST *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 7);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x4242160;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                w1 = 0x3f800000;
                d0 = pP->mSt0;
                d1 = pP->mXyz0;
                d2 = pP->mSt1;
                pMem[2].I32[0] = w0;
                pMem[2].I32[1] = w1;
                pMem[2].I64[1] = d0;
                w0 = ((unsigned int *)&pP->mXyz0)[0];
                w2 = pP->mW + (pP->mH << 15);
                pMem[3].I64[0] = d1;
                pMem[3].I64[1] = d2;
                pMem[4].I64[0] = d0;
                pMem[4].I32[0] = w0 + w2;
                pMem += 5;
                break;
            }
            case 8: {
                SPRT_UV *pP = (SPRT_UV *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 7);
                pMem[0].I64[1] = (unsigned int)(((Attr >> 5) & 0x10) | 0x4343160);
                d0 = Attr & 0x7ff;
                d1 = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                w1 = pP->mUv0;
                pMem[1].I64[0] = d0;
                pMem[1].I64[1] = d1;
                pMem[2].I32[0] = w0;
                pMem[2].I32[2] = w1;
                d2 = pP->mXyz0;
                w0 = pP->mUv1;
                w1 = (int)d2;
                w2 = pP->mW + (pP->mH << 15);
                pMem[3].I64[0] = d2;
                pMem[3].I32[2] = w0;
                pMem[4].I64[0] = d2;
                pMem[4].I32[0] = w1 + w2;
                pMem += 5;
                break;
            }
            case 9: {
                SPRT_EX_UV *pP = (SPRT_EX_UV *)pOt;
                short u0;
                short u1;
                short v0;
                short v1;
                float f0;
                float f1;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                unsigned int w3;
                int sx;
                int sy;
                int ox;
                int oy;
                int sx0;
                int sx1;
                int sy0;
                int sy1;
                float divw;
                int scale;
                f0 = DAT_004b1ba8;
                divw = pP->mDivw;
                f1 = Vu0IntToFloat(pP->mScale);
                scale = (int)(divw * (f0 * f1));
                w1 = pP->mW;
                w2 = pP->mH;
                if (scale == 0) break;
                ox = pP->mOx;
                oy = pP->mOy;
                sx1 = (w1 * scale) >> 12;
                sy1 = (((w2 * scale) >> 12) * 37) >> 6;
                sx = pP->mX;
                sy = pP->mY;
                sx0 = (ox * scale) >> 8;
                sy0 = (((oy * scale) >> 8) * 37) >> 6;
                sx0 += sx;
                sy0 += sy;
                sx1 += sx0;
                sy1 += sy0;
                if ((unsigned int)(sx0 | sy0 | sx1 | sy1) >> 16) break;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 7);
                pMem[0].I64[1] = (unsigned int)(((Attr >> 5) & 0x10) | 0x4343160);
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                if (pP->mFlag & 1) {
                    u1 = pP->mU;
                    v0 = pP->mV;
                    w3 = pP->mZ;
                    u0 = u1 + w1;
                } else {
                    u0 = pP->mU;
                    v0 = pP->mV;
                    w3 = pP->mZ;
                    u1 = u0 + w1;
                }
                v1 = v0 + w2;
                pMem[2].I32[0] = w0;
                pMem[2].I16[4] = u0;
                pMem[2].I16[5] = v0;
                pMem[3].I16[0] = sx0;
                pMem[3].I16[1] = sy0;
                pMem[3].I32[1] = w3;
                pMem[3].I16[4] = u1;
                pMem[3].I16[5] = v1;
                pMem[4].I16[0] = sx1;
                pMem[4].I16[1] = sy1;
                pMem[4].I32[1] = w3;
                pMem += 5;
                break;
            }
            case 37: {
                SPRT_EX_UV_OFFSET *pP = (SPRT_EX_UV_OFFSET *)pOt;
                short u0, u1, v0, v1;
                float f0, divw;
                unsigned int w0, w1, w2;
                int sx, sy, ox, oy, sx0, sx1, sy0, sy1, scale;
                sceVu0IVECTOR ofs_x, ofs_y;
                unsigned int frame_buffer_addr;
                int min_x, max_x, min_y, max_y, avg_x, avg_y;
                float st[4][2];
                f0 = DAT_004b1ba8;
                divw = pP->mDivw;
                scale = (int)(divw * (f0 * Vu0IntToFloat(pP->mScale)));
                w1 = pP->mW;
                w2 = pP->mH;
                if (scale == 0) break;
                ox = pP->mOx;
                oy = pP->mOy;
                sx1 = (w1 * scale) >> 12;
                sy1 = (((w2 * scale) >> 12) * 37) >> 6;
                sx = pP->mX;
                sy = pP->mY;
                sx0 = (ox * scale) >> 8;
                sy0 = (((oy * scale) >> 8) * 37) >> 6;
                sx0 += sx;
                sy0 += sy;
                sx1 += sx0;
                sy1 += sy0;
                if ((unsigned int)(sx0 | sy0 | sx1 | sy1) >> 16) break;
                ofs_x[0] = (pP->mOfs[0][0] * scale) >> 12;
                ofs_x[1] = (pP->mOfs[1][0] * scale) >> 12;
                ofs_x[2] = (pP->mOfs[2][0] * scale) >> 12;
                ofs_x[3] = (pP->mOfs[3][0] * scale) >> 12;
                ofs_y[0] = (pP->mOfs[0][1] * scale) >> 12;
                ofs_y[1] = (pP->mOfs[1][1] * scale) >> 12;
                ofs_y[2] = (pP->mOfs[2][1] * scale) >> 12;
                ofs_y[3] = (pP->mOfs[3][1] * scale) >> 12;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(17, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = 0x80078;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x47;
                pMem[3].I64[0] = 0x31001;
                pMem[4].I64[1] = 6;
                frame_buffer_addr = 0x700;
                pMem[4].I64[0] = frame_buffer_addr | 0x624020000UL;
                pMem[5].I64[1] = 8;
                pMem[5].I64[0] = 0x37c007fc00aUL;
                min_x = sx0 + ofs_x[0];
                max_x = min_x;
                if (sx0 + ofs_x[2] < min_x) min_x = sx0 + ofs_x[2];
                if (sx1 + ofs_x[1] < min_x) min_x = sx1 + ofs_x[1];
                if (sx1 + ofs_x[3] < min_x) min_x = sx1 + ofs_x[3];
                if (max_x < sx0 + ofs_x[2]) max_x = sx0 + ofs_x[2];
                if (max_x < sx1 + ofs_x[1]) max_x = sx1 + ofs_x[1];
                if (max_x < sx1 + ofs_x[3]) max_x = sx1 + ofs_x[3];
                min_y = sy0 + ofs_y[0];
                max_y = min_y;
                if (sy0 + ofs_y[1] < min_y) min_y = sy0 + ofs_y[1];
                if (sy1 + ofs_y[2] < min_y) min_y = sy1 + ofs_y[2];
                if (sy1 + ofs_y[3] < min_y) min_y = sy1 + ofs_y[3];
                if (max_y < sy0 + ofs_y[1]) max_y = sy0 + ofs_y[1];
                if (max_y < sy1 + ofs_y[2]) max_y = sy1 + ofs_y[2];
                if (max_y < sy1 + ofs_y[3]) max_y = sy1 + ofs_y[3];
                if (min_x < 0x7000) min_x = 0x7000;
                if (max_x < 0x7000) max_x = 0x7000;
                if (min_x > 0x8ff0) min_x = 0x8ff0;
                if (max_x > 0x8ff0) max_x = 0x8ff0;
                if (min_y < 0x7900) min_y = 0x7900;
                if (max_y < 0x7900) max_y = 0x7900;
                if (min_y > 0x86f0) min_y = 0x86f0;
                if (max_y > 0x86f0) max_y = 0x86f0;
                min_x -= 0x7000;
                max_x -= 0x7000;
                min_y -= 0x7900;
                max_y -= 0x7900;
                pMem[6].I64[1] = 0x40;
                pMem[6].I64[0] = SCE_GS_SET_SCISSOR(min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[7].I64[1] = 0x18;
                pMem[7].I64[0] = 0x790000007000UL;
                pMem[8].I64[1] = 0;
                pMem[8].I64[0] = 0x116;
                pMem[9].I64[1] = 1;
                pMem[9].I64[0] = 0x808080;
                pMem[10].I64[1] = 3;
                pMem[10].I64[0] = 0x80008;
                pMem[11].I64[1] = 0xd;
                pMem[11].I64[0] = 0x79007000;
                pMem[12].I64[1] = 3;
                pMem[12].I64[0] = 0xe082008;
                pMem[13].I64[1] = 5;
                pMem[13].I64[0] = 0x87009000;
                pMem[14].I64[1] = 0x40;
                pMem[14].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[15].I64[1] = 0x42;
                pMem[15].I64[0] = 0x8000000068UL;
                pMem[16].I64[1] = 8;
                pMem[16].I64[0] = 5;
                pMem[17].I64[1] = 0x18;
                pMem[17].I64[0] = DAT_004ec27c[8];
                pMem += 18;
                if (pP->mFlag & 1) {
                    u1 = pP->mU;
                    v0 = pP->mV;
                    u0 = u1 + w1;
                } else {
                    u0 = pP->mU;
                    v0 = pP->mV;
                    u1 = u0 + w1;
                }
                v1 = v0 + w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 12);
                pMem[0].I32[2] = 0x34343160;
                pMem[0].I32[3] = 0xf434;
                pMem[1].I64[0] = 0x154;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                pMem[2].I32[0] = 0x80000000;
                avg_x = (sx0 + sx1) >> 1;
                pMem[2].I16[4] = u0;
                pMem[2].I16[5] = v0;
                avg_y = (sy0 + sy1) >> 1;
                pMem[3].I16[0] = sx0 + ofs_x[0];
                pMem[3].I16[1] = sy0 + ofs_y[0];
                pMem[3].I32[1] = pP->mZ;
                pMem[3].I16[4] = u1;
                pMem[3].I16[5] = v0;
                pMem[4].I16[0] = sx1 + ofs_x[1];
                pMem[4].I16[1] = sy0 + ofs_y[1];
                pMem[4].I32[1] = pP->mZ;
                pMem[4].I16[4] = u0;
                pMem[4].I16[5] = v1;
                pMem[5].I16[0] = sx0 + ofs_x[2];
                pMem[5].I16[1] = sy1 + ofs_y[2];
                pMem[5].I32[1] = pP->mZ;
                pMem[5].I16[4] = u1;
                pMem[5].I16[5] = v1;
                pMem[6].I16[0] = sx1 + ofs_x[3];
                pMem[6].I16[1] = sy1 + ofs_y[3];
                pMem[6].I32[1] = pP->mZ;
                pMem += 7;
                pMem[3].I16[0] += (unsigned short)((pMem[3].I16[0] - avg_x) >> 4);
                pMem[3].I16[1] += (unsigned short)((pMem[3].I16[1] - avg_y) >> 4);
                pMem[4].I16[0] += (unsigned short)((pMem[4].I16[0] - avg_x) >> 4);
                pMem[4].I16[1] += (unsigned short)((pMem[4].I16[1] - avg_y) >> 4);
                pMem[5].I16[0] += (unsigned short)((pMem[5].I16[0] - avg_x) >> 4);
                pMem[5].I16[1] += (unsigned short)((pMem[5].I16[1] - avg_y) >> 4);
                pMem[6].I16[0] += (unsigned short)((pMem[6].I16[0] - avg_x) >> 4);
                pMem[6].I16[1] += (unsigned short)((pMem[6].I16[1] - avg_y) >> 4);
                pMem[0].I64[0] = SCE_GIF_SET_TAG(7, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = DAT_004ec27c[4] | 0xff00000000000000UL;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x3f;
                pMem[3].I64[0] = 0;
                pMem[4].I64[1] = 8;
                pMem[4].I64[0] = SCE_GS_SET_CLAMP(2, 2, min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[5].I64[1] = 0x42;
                pMem[5].I64[0] = 0x44;
                pMem[6].I64[1] = 0x18;
                pMem[6].I64[0] = 0x790000007000UL;
                pMem[7].I64[1] = 0x47;
                pMem[7].I64[0] = 0x517fd;
                pMem += 8;
                st[0][0] = (float)(sx0 - 0x6ff8 + ofs_x[0]) * (1.0f / 8192.0f);
                st[0][1] = (float)(sy0 - 0x78f8 + ofs_y[0]) * (1.0f / 8192.0f);
                st[1][0] = (float)(sx1 - 0x6ff8 + ofs_x[1]) * (1.0f / 8192.0f);
                st[1][1] = (float)(sy0 - 0x78f8 + ofs_y[1]) * (1.0f / 8192.0f);
                st[2][0] = (float)(sx0 - 0x6ff8 + ofs_x[2]) * (1.0f / 8192.0f);
                st[2][1] = (float)(sy1 - 0x78f8 + ofs_y[2]) * (1.0f / 8192.0f);
                st[3][0] = (float)(sx1 - 0x6ff8 + ofs_x[3]) * (1.0f / 8192.0f);
                st[3][1] = (float)(sy1 - 0x78f8 + ofs_y[3]) * (1.0f / 8192.0f);
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = 0x41241260;
                pMem[0].I32[3] = 0x412412;
                pMem[1].I64[0] = 0x54;
                pMem[1].I64[1] = 0x664020f00UL;
                *(float *)&pMem[2].I32[0] = st[0][0];
                *(float *)&pMem[2].I32[1] = st[0][1];
                pMem[2].I32[2] = pP->mRgba;
                pMem[2].I32[3] = 0x3f800000;
                pMem[3].I16[0] = sx0;
                pMem[3].I16[1] = sy0;
                pMem[3].I32[1] = pP->mZ;
                *(float *)&pMem[3].I32[2] = st[1][0];
                *(float *)&pMem[3].I32[3] = st[1][1];
                pMem[4].I64[0] = pMem[2].I64[1];
                pMem[4].I16[4] = sx1;
                pMem[4].I16[5] = sy0;
                pMem[4].I32[3] = pP->mZ;
                *(float *)&pMem[5].I32[0] = st[2][0];
                *(float *)&pMem[5].I32[1] = st[2][1];
                pMem[5].I64[1] = pMem[2].I64[1];
                pMem[6].I16[0] = sx0;
                pMem[6].I16[1] = sy1;
                pMem[6].I32[1] = pP->mZ;
                *(float *)&pMem[6].I32[2] = st[3][0];
                *(float *)&pMem[6].I32[3] = st[3][1];
                pMem[7].I64[0] = pMem[2].I64[1];
                pMem[7].I16[4] = sx1;
                pMem[7].I16[5] = sy1;
                pMem[7].I32[3] = pP->mZ;
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x18;
                pMem[1].I64[0] = DAT_004ec27c[8];
                pMem[2].I64[1] = 8;
                pMem[2].I64[0] = 0;
                pMem += 3;
                break;
            }
            case 10: {
                SPRT_EX_R_UV *pP = (SPRT_EX_R_UV *)pOt;
                short u0, u1, v0, v1;
                float f0, divw;
                unsigned int w0, w1, w2;
                int sx, sy, sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3, scale, xx, yy;
                f0 = DAT_004b1ba8;
                divw = pP->mDivw;
                w0 = pP->mScale;
                scale = (int)(divw * (f0 * Vu0IntToFloat(w0)));
                if (scale == 0) break;
                w0 = pP->mRot;
                w1 = pP->mW;
                w2 = pP->mH;
                sx = pP->mX;
                sy = pP->mY;
                if (w0) {
                    int hx;
                    Vu0_make_matrix_Z(SPR_MATRIX, (short)(w0 & 0xfff));
                    xx = (w1 * scale) >> 12;
                    hx = (w2 * scale) >> 12;
                    SPR_FVEC_IN[0] = Vu0IntToFloat(xx);
                    SPR_FVEC_IN[1] = Vu0IntToFloat(hx);
                    SPR_FVEC_IN[2] = SPR_FVEC_IN[3] = 0.0f;
                    sceVu0ApplyMatrix(SPR_FVEC_OUT, SPR_MATRIX, SPR_FVEC_IN);
                    sceVu0FTOI0Vector(SPR_IVEC, SPR_FVEC_OUT);
                    SPR_IVEC[1] = (SPR_IVEC[1] * 18) >> 6;
                    hx = SPR_IVEC[0] >> 1;
                    xx = SPR_IVEC[1];
                    sx0 = sx - hx;
                    sx3 = sx + hx;
                    sy3 = sy + xx;
                    sy0 = sy - xx;
                    if ((unsigned int)(sx0 | sy0 | sx3 | sy3) >> 16) break;
                    SPR_FVEC_IN[0] = -SPR_FVEC_IN[0];
                    sceVu0ApplyMatrix(SPR_FVEC_OUT, SPR_MATRIX, SPR_FVEC_IN);
                    sceVu0FTOI0Vector(SPR_IVEC, SPR_FVEC_OUT);
                    SPR_IVEC[1] = (SPR_IVEC[1] * 18) >> 6;
                    hx = SPR_IVEC[0] >> 1;
                    xx = SPR_IVEC[1];
                    sx1 = sx - hx;
                    sx2 = sx + hx;
                    sy1 = sy - xx;
                    sy2 = sy + xx;
                    if ((unsigned int)(sx1 | sy1 | sx2 | sy2) >> 16) break;
                } else {
                    xx = (w1 * scale) >> 13;
                    yy = (((w2 * scale) >> 12) * 18) >> 6;
                    sx2 = sx - xx;
                    sx3 = sx + xx;
                    sy3 = sy + yy;
                    sy1 = sy - yy;
                    sx0 = sx2;
                    sx1 = sx3;
                    sy0 = sy1;
                    sy2 = sy3;
                    if ((unsigned int)(sx2 | sy1 | sx3 | sy3) >> 16) break;
                }
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 11);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x34343160;
                pMem[0].I16[6] = 0x434;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                u0 = pP->mU;
                v0 = pP->mV;
                u1 = u0 + w1;
                v1 = v0 + w2;
                pMem[2].I32[0] = w0;
                pMem[2].I16[4] = u0;
                pMem[2].I16[5] = v0;
                pMem[3].I16[4] = u1;
                pMem[3].I16[5] = v0;
                w0 = pP->mZ;
                pMem[4].I16[4] = u0;
                pMem[4].I16[5] = v1;
                pMem[5].I16[4] = u1;
                pMem[5].I16[5] = v1;
                pMem[3].I16[0] = sx0;
                pMem[3].I16[1] = sy0;
                pMem[3].I32[1] = w0;
                pMem[4].I16[0] = sx1;
                pMem[4].I16[1] = sy1;
                pMem[4].I32[1] = w0;
                pMem[5].I16[0] = sx2;
                pMem[5].I16[1] = sy2;
                pMem[5].I32[1] = w0;
                pMem[6].I16[0] = sx3;
                pMem[6].I16[1] = sy3;
                pMem[6].I32[1] = w0;
                pMem += 7;
                break;
            }
            case 38: {
                SPRT_EX_R_UV_OFFSET *pP = (SPRT_EX_R_UV_OFFSET *)pOt;
                unsigned int frame_buffer_addr;
                short u0, u1, v0, v1;
                float f0, divw;
                unsigned int w0, w1, w2;
                int sx, sy, sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3, scale, xx, yy;
                sceVu0IVECTOR ofs_x, ofs_y;
                int min_x, max_x, min_y, max_y, avg_x, avg_y;
                float st[4][2];
                f0 = DAT_004b1ba8;
                divw = pP->mDivw;
                scale = (int)(divw * (f0 * Vu0IntToFloat(pP->mScale)));
                if (scale == 0) break;
                w0 = pP->mRot;
                w1 = pP->mW;
                w2 = pP->mH;
                sx = pP->mX;
                sy = pP->mY;
                if (w0) {
                    int hx;
                    Vu0_make_matrix_Z(SPR_MATRIX, (short)(w0 & 0xfff));
                    xx = (w1 * scale) >> 12;
                    hx = (w2 * scale) >> 12;
                    SPR_FVEC_IN[0] = Vu0IntToFloat(xx);
                    SPR_FVEC_IN[1] = Vu0IntToFloat(hx);
                    SPR_FVEC_IN[2] = SPR_FVEC_IN[3] = 0.0f;
                    sceVu0ApplyMatrix(SPR_FVEC_OUT, SPR_MATRIX, SPR_FVEC_IN);
                    sceVu0FTOI0Vector(SPR_IVEC, SPR_FVEC_OUT);
                    SPR_IVEC[1] = (SPR_IVEC[1] * 18) >> 6;
                    hx = SPR_IVEC[0] >> 1;
                    xx = SPR_IVEC[1];
                    sx0 = sx - hx;
                    sx3 = sx + hx;
                    sy0 = sy - xx;
                    sy3 = sy + xx;
                    if ((unsigned int)(sx0 | sy0 | sx3 | sy3) >> 16) break;
                    SPR_FVEC_IN[0] = -SPR_FVEC_IN[0];
                    sceVu0ApplyMatrix(SPR_FVEC_OUT, SPR_MATRIX, SPR_FVEC_IN);
                    sceVu0FTOI0Vector(SPR_IVEC, SPR_FVEC_OUT);
                    SPR_IVEC[1] = (SPR_IVEC[1] * 18) >> 6;
                    hx = SPR_IVEC[0] >> 1;
                    xx = SPR_IVEC[1];
                    sx1 = sx - hx;
                    sx2 = sx + hx;
                    sy1 = sy - xx;
                    sy2 = sy + xx;
                    if ((unsigned int)(sx1 | sy1 | sx2 | sy2) >> 16) break;
                } else {
                    xx = (w1 * scale) >> 13;
                    yy = (((w2 * scale) >> 12) * 18) >> 6;
                    sx2 = sx - xx;
                    sy1 = sy - yy;
                    sx3 = sx + xx;
                    sy3 = sy + yy;
                    sx0 = sx2;
                    sx1 = sx3;
                    sy2 = sy3;
                    sy0 = sy1;
                    if ((unsigned int)(sx2 | sy1 | sx3 | sy3) >> 16) break;
                }
                ofs_x[0] = (pP->mOfs[0][0] * scale) >> 12;
                ofs_x[1] = (pP->mOfs[1][0] * scale) >> 12;
                ofs_x[2] = (pP->mOfs[2][0] * scale) >> 12;
                ofs_x[3] = (pP->mOfs[3][0] * scale) >> 12;
                ofs_y[0] = (pP->mOfs[0][1] * scale) >> 12;
                ofs_y[1] = (pP->mOfs[1][1] * scale) >> 12;
                ofs_y[2] = (pP->mOfs[2][1] * scale) >> 12;
                ofs_y[3] = (pP->mOfs[3][1] * scale) >> 12;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(17, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = 0x80078;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x47;
                pMem[3].I64[0] = 0x31001;
                pMem[4].I64[1] = 6;
                frame_buffer_addr = 0x700;
                pMem[4].I64[0] = frame_buffer_addr | 0x624020000UL;
                pMem[5].I64[1] = 8;
                pMem[5].I64[0] = 0x37c007fc00aUL;
                min_x = sx0 + ofs_x[0];
                max_x = min_x;
                if (sx1 + ofs_x[1] < min_x) min_x = sx1 + ofs_x[1];
                if (sx2 + ofs_x[2] < min_x) min_x = sx2 + ofs_x[2];
                if (sx3 + ofs_x[3] < min_x) min_x = sx3 + ofs_x[3];
                if (max_x < sx1 + ofs_x[1]) max_x = sx1 + ofs_x[1];
                if (max_x < sx2 + ofs_x[2]) max_x = sx2 + ofs_x[2];
                if (max_x < sx3 + ofs_x[3]) max_x = sx3 + ofs_x[3];
                min_y = sy0 + ofs_y[0];
                max_y = min_y;
                if (sy1 + ofs_y[1] < min_y) min_y = sy1 + ofs_y[1];
                if (sy2 + ofs_y[2] < min_y) min_y = sy2 + ofs_y[2];
                if (sy3 + ofs_y[3] < min_y) min_y = sy3 + ofs_y[3];
                if (max_y < sy1 + ofs_y[1]) max_y = sy1 + ofs_y[1];
                if (max_y < sy2 + ofs_y[2]) max_y = sy2 + ofs_y[2];
                if (max_y < sy3 + ofs_y[3]) max_y = sy3 + ofs_y[3];
                if (min_x < 0x7000) min_x = 0x7000;
                if (max_x < 0x7000) max_x = 0x7000;
                if (min_x > 0x8ff0) min_x = 0x8ff0;
                if (max_x > 0x8ff0) max_x = 0x8ff0;
                if (min_y < 0x7900) min_y = 0x7900;
                if (max_y < 0x7900) max_y = 0x7900;
                if (min_y > 0x86f0) min_y = 0x86f0;
                if (max_y > 0x86f0) max_y = 0x86f0;
                min_x -= 0x7000;
                max_x -= 0x7000;
                min_y -= 0x7900;
                max_y -= 0x7900;
                pMem[6].I64[1] = 0x40;
                pMem[6].I64[0] = SCE_GS_SET_SCISSOR(min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[7].I64[1] = 0x18;
                pMem[7].I64[0] = 0x790000007000UL;
                pMem[8].I64[1] = 0;
                pMem[8].I64[0] = 0x116;
                pMem[9].I64[1] = 1;
                pMem[9].I64[0] = 0x808080;
                pMem[10].I64[1] = 3;
                pMem[10].I64[0] = 0x80008;
                pMem[11].I64[1] = 0xd;
                pMem[11].I64[0] = 0x79007000;
                pMem[12].I64[1] = 3;
                pMem[12].I64[0] = 0xe082008;
                pMem[13].I64[1] = 5;
                pMem[13].I64[0] = 0x87009000;
                pMem[14].I64[1] = 0x40;
                pMem[14].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[15].I64[1] = 0x42;
                pMem[15].I64[0] = 0x8000000068UL;
                pMem[16].I64[1] = 8;
                pMem[16].I64[0] = 5;
                pMem[17].I64[1] = 0x18;
                pMem[17].I64[0] = DAT_004ec27c[8];
                pMem += 18;
                u0 = pP->mU;
                v0 = pP->mV;
                u1 = u0 + w1;
                v1 = v0 + w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 12);
                pMem[0].I32[2] = 0x34343160;
                pMem[0].I32[3] = 0xf434;
                pMem[1].I64[0] = 0x154;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                pMem[2].I32[0] = 0x80000000;
                avg_x = (sx0 + sx1 + sx2 + sx3) >> 2;
                pMem[2].I16[4] = u0;
                pMem[2].I16[5] = v0;
                pMem[3].I16[0] = sx0 + ofs_x[0];
                avg_y = (sy0 + sy1 + sy2 + sy3) >> 2;
                pMem[3].I16[1] = sy0 + ofs_y[0];
                pMem[3].I32[1] = pP->mZ;
                pMem[3].I16[4] = u1;
                pMem[3].I16[5] = v0;
                pMem[4].I16[0] = sx1 + ofs_x[1];
                pMem[4].I16[1] = sy1 + ofs_y[1];
                pMem[4].I32[1] = pP->mZ;
                pMem[4].I16[4] = u0;
                pMem[4].I16[5] = v1;
                pMem[5].I16[0] = sx2 + ofs_x[2];
                pMem[5].I16[1] = sy2 + ofs_y[2];
                pMem[5].I32[1] = pP->mZ;
                pMem[5].I16[4] = u1;
                pMem[5].I16[5] = v1;
                pMem[6].I16[0] = sx3 + ofs_x[3];
                pMem[6].I16[1] = sy3 + ofs_y[3];
                pMem[6].I32[1] = pP->mZ;
                pMem[3].I16[0] += (unsigned short)((pMem[3].I16[0] - avg_x) >> 4);
                pMem[3].I16[1] += (unsigned short)((pMem[3].I16[1] - avg_y) >> 4);
                pMem[4].I16[0] += (unsigned short)((pMem[4].I16[0] - avg_x) >> 4);
                pMem[4].I16[1] += (unsigned short)((pMem[4].I16[1] - avg_y) >> 4);
                pMem[5].I16[0] += (unsigned short)((pMem[5].I16[0] - avg_x) >> 4);
                pMem[5].I16[1] += (unsigned short)((pMem[5].I16[1] - avg_y) >> 4);
                pMem[6].I16[0] += (unsigned short)((pMem[6].I16[0] - avg_x) >> 4);
                pMem[6].I16[1] += (unsigned short)((pMem[6].I16[1] - avg_y) >> 4);
                pMem += 7;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(7, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = DAT_004ec27c[4] | 0xff00000000000000UL;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x3f;
                pMem[3].I64[0] = 0;
                pMem[4].I64[1] = 8;
                pMem[4].I64[0] = SCE_GS_SET_CLAMP(2, 2, min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[5].I64[1] = 0x42;
                pMem[5].I64[0] = 0x8000000064UL;
                pMem[5].I64[0] = 0x44;
                pMem[6].I64[1] = 0x18;
                pMem[6].I64[0] = 0x790000007000UL;
                pMem[7].I64[1] = 0x47;
                pMem[7].I64[0] = 0x517fd;
                pMem += 8;
                st[0][0] = (float)(sx0 - 0x6ff8 + ofs_x[0]) * (1.0f / 8192.0f);
                st[0][1] = (float)(sy0 - 0x78f8 + ofs_y[0]) * (1.0f / 8192.0f);
                st[1][0] = (float)(sx1 - 0x6ff8 + ofs_x[1]) * (1.0f / 8192.0f);
                st[1][1] = (float)(sy1 - 0x78f8 + ofs_y[1]) * (1.0f / 8192.0f);
                st[2][0] = (float)(sx2 - 0x6ff8 + ofs_x[2]) * (1.0f / 8192.0f);
                st[2][1] = (float)(sy2 - 0x78f8 + ofs_y[2]) * (1.0f / 8192.0f);
                st[3][0] = (float)(sx3 - 0x6ff8 + ofs_x[3]) * (1.0f / 8192.0f);
                st[3][1] = (float)(sy3 - 0x78f8 + ofs_y[3]) * (1.0f / 8192.0f);
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = 0x41241260;
                pMem[0].I32[3] = 0x412412;
                pMem[1].I64[0] = 0x54;
                pMem[1].I64[1] = 0x664020f00UL;
                *(float *)&pMem[2].I32[0] = st[0][0];
                *(float *)&pMem[2].I32[1] = st[0][1];
                pMem[2].I32[2] = pP->mRgba;
                pMem[2].I32[3] = 0x3f800000;
                pMem[3].I16[0] = sx0;
                pMem[3].I16[1] = sy0;
                pMem[3].I32[1] = pP->mZ;
                *(float *)&pMem[3].I32[2] = st[1][0];
                *(float *)&pMem[3].I32[3] = st[1][1];
                pMem[4].I64[0] = pMem[2].I64[1];
                pMem[4].I16[4] = sx1;
                pMem[4].I16[5] = sy1;
                pMem[4].I32[3] = pP->mZ;
                *(float *)&pMem[5].I32[0] = st[2][0];
                *(float *)&pMem[5].I32[1] = st[2][1];
                pMem[5].I64[1] = pMem[2].I64[1];
                pMem[6].I16[0] = sx2;
                pMem[6].I16[1] = sy2;
                pMem[6].I32[1] = pP->mZ;
                *(float *)&pMem[6].I32[2] = st[3][0];
                *(float *)&pMem[6].I32[3] = st[3][1];
                pMem[7].I64[0] = pMem[2].I64[1];
                pMem[7].I16[4] = sx3;
                pMem[7].I16[5] = sy3;
                pMem[7].I32[3] = pP->mZ;
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x18;
                pMem[1].I64[0] = DAT_004ec27c[8];
                pMem[2].I64[1] = 8;
                pMem[2].I64[0] = 0;
                pMem += 3;
                break;
            }
            case 12: {
                POLY_F3 *pP = (POLY_F3 *)pOt;
                unsigned long d0, d1, d2;
                unsigned int w0;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 5);
                pMem[0].I32[2] = 0x44410;
                w0 = pP->mRgba;
                d0 = pP->mXyz0;
                d1 = pP->mXyz1;
                d2 = pP->mXyz2;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem[2].I64[1] = d1;
                pMem[3].I64[0] = d2;
                pMem += 4;
                break;
            }
            case 13: {
                POLY_F3 *pP = (POLY_F3 *)pOt;
                unsigned long d0, d1, d2, d3;
                unsigned int w0;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
                pMem[0].I32[2] = 0x444410;
                w0 = pP->mRgba;
                d0 = pP->mXyz0;
                d1 = pP->mXyz1;
                d2 = pP->mXyz2;
                d3 = pP->mXyz3;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem[2].I64[1] = d1;
                pMem[3].I64[0] = d2;
                pMem[3].I64[1] = d3;
                pMem += 4;
                break;
            }
            case 14: {
                POLY_FT4_ST *pP = (POLY_FT4_ST *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned long d3;
                unsigned int w0;
                float f0;
                float f1;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 11);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x42142160;
                pMem[0].I16[6] = 0x421;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                f0 = pP->mQ0;
                d0 = pP->mSt0;
                d1 = pP->mXyz0;
                pMem[2].I32[0] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                pMem[3].I64[0] = d1;
                f0 = pP->mQ1;
                d0 = pP->mSt1;
                d1 = pP->mXyz1;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[3].I32[3] = f0;
                f0 = pP->mQ2;
                d2 = pP->mSt2;
                d3 = pP->mXyz2;
                pMem[4].I64[0] = d0;
                pMem[4].I64[1] = d1;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f0;
                pMem[5].I64[1] = d2;
                pMem[6].I64[0] = d3;
                pMem += 7;
                break;
            }
            case 15: {
                POLY_FT4_ST *pP = (POLY_FT4_ST *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned long d3;
                unsigned int w0;
                float f0;
                float f1;
                float f2;
                float f3;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x42142160;
                pMem[0].I32[3] = 0x421421;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                f0 = pP->mQ0;
                d0 = pP->mSt0;
                pMem[2].I32[0] = w0;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                d1 = pP->mXyz0;
                f0 = pP->mQ1;
                d2 = pP->mSt1;
                d3 = pP->mXyz1;
                pMem[3].I64[0] = d1;
                *(float *)&pMem[3].I32[3] = f0;
                pMem[4].I64[0] = d2;
                pMem[4].I64[1] = d3;
                f0 = pP->mQ2;
                d0 = pP->mSt2;
                d1 = pP->mXyz2;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f0;
                f0 = pP->mQ3;
                d2 = pP->mSt3;
                d3 = pP->mXyz3;
                pMem[5].I64[1] = d0;
                pMem[6].I64[0] = d1;
                pMem[6].I32[2] = w0;
                *(float *)&pMem[6].I32[3] = f0;
                pMem[7].I64[0] = d2;
                pMem[7].I64[1] = d3;
                pMem += 8;
                break;
            }
            case 35: {
                POLY_FT4_ST_OFFSET *pP = (POLY_FT4_ST_OFFSET *)pOt;
                unsigned int frame_buffer_addr;
                unsigned long d0, d1, d2, d3;
                unsigned int w0;
                float f0, f1, f2, f3;
                unsigned short min_x, max_x, min_y, max_y;
                int avg_x, avg_y;
                sceVu0FMATRIX st;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(17, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = 0x80078;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x47;
                pMem[3].I64[0] = 0x31001;
                pMem[4].I64[1] = 6;
                frame_buffer_addr = 0x700;
                pMem[4].I64[0] = frame_buffer_addr | 0x624020000UL;
                pMem[5].I64[1] = 8;
                pMem[5].I64[0] = 0x37c007fc00aUL;
                min_x = ((unsigned short *)&pP->mXyz0)[0] + pP->mOfs[0][0];
                max_x = min_x;
                if (((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0] < min_x) min_x = ((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0];
                if (((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0] < min_x) min_x = ((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0];
                if (((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0] < min_x) min_x = ((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0];
                if (((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0] > max_x) max_x = ((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0];
                if (((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0] > max_x) max_x = ((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0];
                if (((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0] > max_x) max_x = ((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0];
                min_y = ((unsigned short *)&pP->mXyz0)[1] + pP->mOfs[0][1];
                max_y = min_y;
                if (((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1] < min_y) min_y = ((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1];
                if (((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1] < min_y) min_y = ((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1];
                if (((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1] < min_y) min_y = ((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1];
                if (((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1] > max_y) max_y = ((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1];
                if (((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1] > max_y) max_y = ((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1];
                if (((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1] > max_y) max_y = ((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1];
                if (min_x < 0x7000) min_x = 0x7000;
                if (max_x < 0x7000) max_x = 0x7000;
                if (min_x > 0x8ff0) min_x = 0x8ff0;
                if (max_x > 0x8ff0) max_x = 0x8ff0;
                if (min_y < 0x7900) min_y = 0x7900;
                if (max_y < 0x7900) max_y = 0x7900;
                if (min_y > 0x86f0) min_y = 0x86f0;
                if (max_y > 0x86f0) max_y = 0x86f0;
                min_x -= 0x7000;
                max_x -= 0x7000;
                min_y -= 0x7900;
                max_y -= 0x7900;
                pMem[6].I64[1] = 0x40;
                pMem[6].I64[0] = SCE_GS_SET_SCISSOR(min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[7].I64[1] = 0x18;
                pMem[7].I64[0] = 0x790000007000UL;
                pMem[8].I64[1] = 0;
                pMem[8].I64[0] = 0x116;
                pMem[9].I64[1] = 1;
                pMem[9].I64[0] = 0x808080;
                pMem[10].I64[1] = 3;
                pMem[10].I64[0] = 0x80008;
                pMem[11].I64[1] = 0xd;
                pMem[11].I64[0] = 0x79007000;
                pMem[12].I64[1] = 3;
                pMem[12].I64[0] = 0xe082008;
                pMem[13].I64[1] = 5;
                pMem[13].I64[0] = 0x87009000;
                pMem[14].I64[1] = 0x40;
                pMem[14].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[15].I64[1] = 0x42;
                pMem[15].I64[0] = 0x8000000068UL;
                pMem[16].I64[1] = 8;
                pMem[16].I64[0] = 5;
                pMem[17].I64[1] = 0x18;
                pMem[17].I64[0] = DAT_004ec27c[8];
                pMem += 18;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x42142160;
                pMem[0].I32[3] = 0x421421;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = 0x80000000;
                f0 = pP->mQ0;
                d0 = pP->mSt0;
                pMem[2].I32[0] = w0;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                d1 = pP->mXyz0;
                f1 = pP->mQ1;
                d2 = pP->mSt1;
                d3 = pP->mXyz1;
                pMem[3].I64[0] = d1;
                *(float *)&pMem[3].I32[3] = f1;
                pMem[4].I64[0] = d2;
                pMem[4].I64[1] = d3;
                f2 = pP->mQ2;
                d0 = pP->mSt2;
                d1 = pP->mXyz2;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f2;
                f3 = pP->mQ3;
                d2 = pP->mSt3;
                d3 = pP->mXyz3;
                pMem[5].I64[1] = d0;
                pMem[6].I64[0] = d1;
                pMem[6].I32[2] = w0;
                *(float *)&pMem[6].I32[3] = f3;
                pMem[7].I64[0] = d2;
                pMem[7].I64[1] = d3;
                avg_x = (pMem[3].I16[0] + pMem[4].I16[4] + pMem[6].I16[0] + pMem[7].I16[4]) >> 2;
                avg_y = (pMem[3].I16[1] + pMem[4].I16[5] + pMem[6].I16[1] + pMem[7].I16[5]) >> 2;
                pMem[3].I16[0] += (unsigned short)(pP->mOfs[0][0] + ((pMem[3].I16[0] - avg_x) >> 4));
                pMem[3].I16[1] += (unsigned short)(pP->mOfs[0][1] + ((pMem[3].I16[1] - avg_y) >> 4));
                pMem[4].I16[4] += (unsigned short)(pP->mOfs[1][0] + ((pMem[4].I16[4] - avg_x) >> 4));
                pMem[4].I16[5] += (unsigned short)(pP->mOfs[1][1] + ((pMem[4].I16[5] - avg_y) >> 4));
                pMem[6].I16[0] += (unsigned short)(pP->mOfs[2][0] + ((pMem[6].I16[0] - avg_x) >> 4));
                pMem[6].I16[1] += (unsigned short)(pP->mOfs[2][1] + ((pMem[6].I16[1] - avg_y) >> 4));
                pMem[7].I16[4] += (unsigned short)(pP->mOfs[3][0] + ((pMem[7].I16[4] - avg_x) >> 4));
                pMem[7].I16[5] += (unsigned short)(pP->mOfs[3][1] + ((pMem[7].I16[5] - avg_y) >> 4));
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(7, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = DAT_004ec27c[4] | 0xff00000000000000UL;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x3f;
                pMem[3].I64[0] = 0;
                pMem[4].I64[1] = 8;
                pMem[4].I64[0] = SCE_GS_SET_CLAMP(2, 2, min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[5].I64[1] = 0x42;
                pMem[5].I64[0] = 0x44;
                pMem[6].I64[1] = 0x18;
                pMem[6].I64[0] = 0x790000007000UL;
                pMem[7].I64[1] = 0x47;
                pMem[7].I64[0] = 0x517fd;
                pMem += 8;
                pP->mQ0 = pP->mQ1 = pP->mQ2 = pP->mQ3 = 1.0f;
                st[0][0] = pP->mQ0 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz0)[0] - 0x6ff8 + pP->mOfs[0][0]));
                st[0][1] = pP->mQ0 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz0)[1] - 0x78f8 + pP->mOfs[0][1]));
                st[1][0] = pP->mQ1 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz1)[0] - 0x6ff8 + pP->mOfs[1][0]));
                st[1][1] = pP->mQ1 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz1)[1] - 0x78f8 + pP->mOfs[1][1]));
                st[2][0] = pP->mQ2 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz2)[0] - 0x6ff8 + pP->mOfs[2][0]));
                st[2][1] = pP->mQ2 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz2)[1] - 0x78f8 + pP->mOfs[2][1]));
                st[3][0] = pP->mQ3 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz3)[0] - 0x6ff8 + pP->mOfs[3][0]));
                st[3][1] = pP->mQ3 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz3)[1] - 0x78f8 + pP->mOfs[3][1]));
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = 0x42142160;
                pMem[0].I32[3] = 0x421421;
                pMem[1].I64[0] = (Attr & 0x7ff) & ~0x208UL;
                pMem[1].I64[1] = 0x664020f00UL;
                w0 = pP->mRgba;
                f0 = pP->mQ0;
                d0 = *(unsigned long *)st[0];
                pMem[2].I32[0] = w0;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                d1 = pP->mXyz0;
                f1 = pP->mQ1;
                d2 = *(unsigned long *)st[1];
                d3 = pP->mXyz1;
                pMem[3].I64[0] = d1;
                *(float *)&pMem[3].I32[3] = f1;
                pMem[4].I64[0] = d2;
                pMem[4].I64[1] = d3;
                f2 = pP->mQ2;
                d0 = *(unsigned long *)st[2];
                d1 = pP->mXyz2;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f2;
                f3 = pP->mQ3;
                d2 = *(unsigned long *)st[3];
                d3 = pP->mXyz3;
                pMem[5].I64[1] = d0;
                pMem[6].I64[0] = d1;
                pMem[6].I32[2] = w0;
                *(float *)&pMem[6].I32[3] = f3;
                pMem[7].I64[0] = d2;
                pMem[7].I64[1] = d3;
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x18;
                pMem[1].I64[0] = DAT_004ec27c[8];
                pMem[2].I64[1] = 8;
                pMem[2].I64[0] = 0;
                pMem += 3;
                break;
            }
            case 36: {
                POLY_FT4_ST_OFFSET *pP = (POLY_FT4_ST_OFFSET *)pOt;
                unsigned int frame_buffer_addr;
                unsigned long d0, d1, d2, d3;
                unsigned int w0;
                float f0, f1, f2, f3;
                unsigned short min_x, max_x, min_y, max_y;
                int avg_x, avg_y;
                sceVu0FMATRIX st;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(17, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = 0x80078;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x47;
                pMem[3].I64[0] = 0x31001;
                pMem[4].I64[1] = 6;
                frame_buffer_addr = 0x700;
                pMem[4].I64[0] = frame_buffer_addr | 0x624020000UL;
                pMem[5].I64[1] = 8;
                pMem[5].I64[0] = 0x37c007fc00aUL;
                min_x = ((unsigned short *)&pP->mXyz0)[0] + pP->mOfs[0][0];
                max_x = min_x;
                if (((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0] < min_x) min_x = ((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0];
                if (((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0] < min_x) min_x = ((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0];
                if (((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0] < min_x) min_x = ((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0];
                if (((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0] > max_x) max_x = ((unsigned short *)&pP->mXyz1)[0] + pP->mOfs[1][0];
                if (((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0] > max_x) max_x = ((unsigned short *)&pP->mXyz2)[0] + pP->mOfs[2][0];
                if (((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0] > max_x) max_x = ((unsigned short *)&pP->mXyz3)[0] + pP->mOfs[3][0];
                min_y = ((unsigned short *)&pP->mXyz0)[1] + pP->mOfs[0][1];
                max_y = min_y;
                if (((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1] < min_y) min_y = ((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1];
                if (((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1] < min_y) min_y = ((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1];
                if (((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1] < min_y) min_y = ((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1];
                if (((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1] > max_y) max_y = ((unsigned short *)&pP->mXyz1)[1] + pP->mOfs[1][1];
                if (((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1] > max_y) max_y = ((unsigned short *)&pP->mXyz2)[1] + pP->mOfs[2][1];
                if (((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1] > max_y) max_y = ((unsigned short *)&pP->mXyz3)[1] + pP->mOfs[3][1];
                if (min_x < 0x7000) min_x = 0x7000;
                if (max_x < 0x7000) max_x = 0x7000;
                if (min_x > 0x8ff0) min_x = 0x8ff0;
                if (max_x > 0x8ff0) max_x = 0x8ff0;
                if (min_y < 0x7900) min_y = 0x7900;
                if (max_y < 0x7900) max_y = 0x7900;
                if (min_y > 0x86f0) min_y = 0x86f0;
                if (max_y > 0x86f0) max_y = 0x86f0;
                min_x -= 0x7000;
                max_x -= 0x7000;
                min_y -= 0x7900;
                max_y -= 0x7900;
                pMem[6].I64[1] = 0x40;
                pMem[6].I64[0] = SCE_GS_SET_SCISSOR(min_x >> 4, max_x >> 4, min_y >> 4, max_y >> 4);
                pMem[7].I64[1] = 0x18;
                pMem[7].I64[0] = 0x790000007000UL;
                pMem[8].I64[1] = 0;
                pMem[8].I64[0] = 0x116;
                pMem[9].I64[1] = 1;
                pMem[9].I64[0] = 0x808080;
                pMem[10].I64[1] = 3;
                pMem[10].I64[0] = 0x80008;
                pMem[11].I64[1] = 0x7f;
                pMem[11].I64[0] = 0x7f;
                pMem[12].I64[1] = 3;
                pMem[12].I64[0] = 0xe082008;
                pMem[13].I64[1] = 0x7f;
                pMem[13].I64[0] = 0x7f;
                pMem[14].I64[1] = 0x40;
                pMem[14].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[15].I64[1] = 0x42;
                pMem[15].I64[0] = 0x8000000068UL;
                pMem[16].I64[1] = 8;
                pMem[16].I64[0] = 5;
                pMem[17].I64[1] = 0x18;
                pMem[17].I64[0] = DAT_004ec27c[8];
                pMem += 18;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x42142160;
                pMem[0].I32[3] = 0x421421;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = 0x80000000;
                f0 = pP->mQ0;
                d0 = pP->mSt0;
                pMem[2].I32[0] = w0;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                d1 = pP->mXyz0;
                f1 = pP->mQ1;
                d2 = pP->mSt1;
                d3 = pP->mXyz1;
                pMem[3].I64[0] = d1;
                *(float *)&pMem[3].I32[3] = f1;
                pMem[4].I64[0] = d2;
                pMem[4].I64[1] = d3;
                f2 = pP->mQ2;
                d0 = pP->mSt2;
                d1 = pP->mXyz2;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f2;
                f3 = pP->mQ3;
                d2 = pP->mSt3;
                d3 = pP->mXyz3;
                pMem[5].I64[1] = d0;
                pMem[6].I64[0] = d1;
                pMem[6].I32[2] = w0;
                *(float *)&pMem[6].I32[3] = f3;
                pMem[7].I64[0] = d2;
                pMem[7].I64[1] = d3;
                avg_x = (pMem[3].I16[0] + pMem[4].I16[4] + pMem[6].I16[0] + pMem[7].I16[4]) >> 2;
                avg_y = (pMem[3].I16[1] + pMem[4].I16[5] + pMem[6].I16[1] + pMem[7].I16[5]) >> 2;
                pMem[3].I16[0] += (unsigned short)(pP->mOfs[0][0] + ((pMem[3].I16[0] - avg_x) >> 4));
                pMem[3].I16[1] += (unsigned short)(pP->mOfs[0][1] + ((pMem[3].I16[1] - avg_y) >> 4));
                pMem[4].I16[4] += (unsigned short)(pP->mOfs[1][0] + ((pMem[4].I16[4] - avg_x) >> 4));
                pMem[4].I16[5] += (unsigned short)(pP->mOfs[1][1] + ((pMem[4].I16[5] - avg_y) >> 4));
                pMem[6].I16[0] += (unsigned short)(pP->mOfs[2][0] + ((pMem[6].I16[0] - avg_x) >> 4));
                pMem[6].I16[1] += (unsigned short)(pP->mOfs[2][1] + ((pMem[6].I16[1] - avg_y) >> 4));
                pMem[7].I16[4] += (unsigned short)(pP->mOfs[3][0] + ((pMem[7].I16[4] - avg_x) >> 4));
                pMem[7].I16[5] += (unsigned short)(pP->mOfs[3][1] + ((pMem[7].I16[5] - avg_y) >> 4));
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(7, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x4c;
                pMem[1].I64[0] = DAT_004ec27c[4] | 0xff00000000000000UL;
                pMem[2].I64[1] = 0x40;
                pMem[2].I64[0] = SCE_GS_SET_SCISSOR(0, 0x1ff, 0, 0xdf);
                pMem[3].I64[1] = 0x3f;
                pMem[3].I64[0] = 0;
                pMem[4].I64[1] = 8;
                pMem[4].I64[0] = 0x37c007fc00aUL;
                pMem[5].I64[1] = 0x42;
                pMem[5].I64[0] = 0x44;
                pMem[6].I64[1] = 0x18;
                pMem[6].I64[0] = 0x790000007000UL;
                pMem[7].I64[1] = 0x47;
                pMem[7].I64[0] = 0x517fd;
                pMem += 8;
                pP->mQ0 = pP->mQ1 = pP->mQ2 = pP->mQ3 = 1.0f;
                st[0][0] = pP->mQ0 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz0)[0] - 0x6ff8 + pP->mOfs[0][0]));
                st[0][1] = pP->mQ0 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz0)[1] - 0x78f8 + pP->mOfs[0][1]));
                st[1][0] = pP->mQ1 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz1)[0] - 0x6ff8 + pP->mOfs[1][0]));
                st[1][1] = pP->mQ1 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz1)[1] - 0x78f8 + pP->mOfs[1][1]));
                st[2][0] = pP->mQ2 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz2)[0] - 0x6ff8 + pP->mOfs[2][0]));
                st[2][1] = pP->mQ2 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz2)[1] - 0x78f8 + pP->mOfs[2][1]));
                st[3][0] = pP->mQ3 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz3)[0] - 0x6ff8 + pP->mOfs[3][0]));
                st[3][1] = pP->mQ3 * ((1.0f / 8192.0f) * (float)(((unsigned short *)&pP->mXyz3)[1] - 0x78f8 + pP->mOfs[3][1]));
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = 0x42142160;
                pMem[0].I32[3] = 0x421421;
                pMem[1].I64[0] = (Attr & 0x7ff) & ~0x208UL;
                pMem[1].I64[1] = 0x664020f00UL;
                w0 = pP->mRgba;
                f0 = pP->mQ0;
                d0 = *(unsigned long *)st[0];
                pMem[2].I32[0] = w0;
                pMem[3].I32[2] = w0;
                *(float *)&pMem[2].I32[1] = f0;
                pMem[2].I64[1] = d0;
                d1 = pP->mXyz0;
                f1 = pP->mQ1;
                d2 = *(unsigned long *)st[1];
                d3 = pP->mXyz1;
                pMem[3].I64[0] = d1;
                *(float *)&pMem[3].I32[3] = f1;
                pMem[4].I64[0] = d2;
                pMem[4].I64[1] = d3;
                f2 = pP->mQ2;
                d0 = *(unsigned long *)st[2];
                d1 = pP->mXyz2;
                pMem[5].I32[0] = w0;
                *(float *)&pMem[5].I32[1] = f2;
                f3 = pP->mQ3;
                d2 = *(unsigned long *)st[3];
                d3 = pP->mXyz3;
                pMem[5].I64[1] = d0;
                pMem[6].I64[0] = d1;
                pMem[6].I32[2] = w0;
                *(float *)&pMem[6].I32[3] = f3;
                pMem[7].I64[0] = d2;
                pMem[7].I64[1] = d3;
                pMem += 8;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
                pMem[0].I64[1] = 0xe;
                pMem[1].I64[1] = 0x18;
                pMem[1].I64[0] = DAT_004ec27c[8];
                pMem[2].I64[1] = 8;
                pMem[2].I64[0] = 0;
                pMem += 3;
                break;
            }
            case 16: {
                POLY_FT4_UV *pP = (POLY_FT4_UV *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 9);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x34343160;
                pMem[0].I16[6] = 4;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                w1 = pP->mUv0;
                d1 = pP->mXyz0;
                w2 = pP->mUv1;
                pMem[2].I32[0] = w0;
                pMem[2].I32[2] = w1;
                pMem[3].I64[0] = d1;
                pMem[3].I32[2] = w2;
                d0 = pP->mXyz1;
                w0 = pP->mUv2;
                d1 = pP->mXyz2;
                pMem[4].I64[0] = d0;
                pMem[4].I32[2] = w0;
                pMem[5].I64[0] = d1;
                pMem += 6;
                break;
            }
            case 17: {
                POLY_FT4_UV *pP = (POLY_FT4_UV *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 11);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x34343160;
                pMem[0].I16[6] = 0x434;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba;
                w1 = pP->mUv0;
                d0 = pP->mXyz0;
                pMem[2].I32[0] = w0;
                pMem[2].I32[2] = w1;
                w0 = pP->mUv1;
                d1 = pP->mXyz1;
                w1 = pP->mUv2;
                pMem[3].I64[0] = d0;
                pMem[3].I32[2] = w0;
                pMem[4].I64[0] = d1;
                pMem[4].I32[2] = w1;
                d0 = pP->mXyz2;
                w0 = pP->mUv3;
                d1 = pP->mXyz3;
                pMem[5].I64[0] = d0;
                pMem[5].I32[2] = w0;
                pMem[6].I64[0] = d1;
                pMem += 7;
                break;
            }
            case 21: {
                POLY_GT4_UV *pP = (POLY_GT4_UV *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 11);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x43143160;
                pMem[0].I32[3] = 0x431;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w2 = pP->mRgba0;
                w0 = pP->mUv0;
                d0 = pP->mXyz0;
                w1 = pP->mRgba1;
                pMem[2].I32[0] = w2;
                pMem[2].I32[2] = w0;
                pMem[3].I64[0] = d0;
                pMem[3].I32[2] = w1;
                w2 = pP->mUv1;
                d0 = pP->mXyz1;
                w0 = pP->mRgba2;
                w1 = pP->mUv2;
                d1 = pP->mXyz2;
                pMem[4].I32[0] = w2;
                pMem[4].I64[1] = d0;
                pMem[5].I32[0] = w0;
                pMem[5].I32[2] = w1;
                pMem[6].I64[0] = d1;
                pMem += 7;
                break;
            }
            case 22: {
                POLY_GT4_UV *pP = (POLY_GT4_UV *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                unsigned int w2;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 14);
                pMem[0].I32[2] = ((Attr >> 5) & 0x10) | 0x43143160;
                pMem[0].I32[3] = 0x431431;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                w0 = pP->mRgba0;
                w1 = pP->mUv0;
                d0 = pP->mXyz0;
                w2 = pP->mRgba1;
                pMem[2].I32[0] = w0;
                pMem[2].I32[2] = w1;
                pMem[3].I64[0] = d0;
                pMem[3].I32[2] = w2;
                w0 = pP->mUv1;
                d0 = pP->mXyz1;
                w1 = pP->mRgba2;
                w2 = pP->mUv2;
                pMem[4].I64[0] = w0;
                pMem[4].I64[1] = d0;
                pMem[5].I64[0] = w1;
                pMem[5].I64[1] = w2;
                d0 = pP->mXyz2;
                w0 = pP->mRgba3;
                w1 = pP->mUv3;
                d1 = pP->mXyz3;
                pMem[6].I64[0] = d0;
                pMem[6].I64[1] = w0;
                pMem[7].I64[0] = w1;
                pMem[7].I64[1] = d1;
                pMem += 8;
                break;
            }
            case 18: {
                LINE_G2 *pP = (LINE_G2 *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 5);
                pMem[0].I32[2] = 0x41410;
                w0 = pP->mRgba0;
                d0 = pP->mXyz0;
                w1 = pP->mRgba1;
                d1 = pP->mXyz1;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem[2].I32[2] = w1;
                pMem[3].I64[0] = d1;
                pMem += 4;
                break;
            }
            case 19: {
                POLY_G3 *pP = (POLY_G3 *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 7);
                pMem[0].I32[2] = 0x4141410;
                w0 = pP->mRgba0;
                d0 = pP->mXyz0;
                w1 = pP->mRgba1;
                pMem[1].I64[0] = pP->mAttr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem[2].I32[2] = w1;
                d0 = pP->mXyz1;
                w0 = pP->mRgba2;
                d1 = pP->mXyz2;
                pMem[3].I64[0] = d0;
                pMem[3].I32[2] = w0;
                pMem[4].I64[0] = d1;
                pMem += 5;
                break;
            }
            case 20: {
                POLY_G4 *pP = (POLY_G4 *)pOt;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int w1;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 9);
                pMem[0].I32[2] = 0x14141410;
                pMem[0].I32[3] = 4;
                w0 = pP->mRgba0;
                d0 = pP->mXyz0;
                w1 = pP->mRgba1;
                d1 = pP->mXyz1;
                pMem[1].I64[0] = pP->mAttr & 0x7ff;
                pMem[1].I32[2] = w0;
                pMem[2].I64[0] = d0;
                pMem[2].I32[2] = w1;
                pMem[3].I64[0] = d1;
                w0 = pP->mRgba2;
                d0 = pP->mXyz2;
                w1 = pP->mRgba3;
                d1 = pP->mXyz3;
                pMem[3].I32[2] = w0;
                pMem[4].I64[0] = d0;
                pMem[4].I32[2] = w1;
                pMem[5].I64[0] = d1;
                pMem += 6;
                break;
            }
            case 23:
            case 24: {
                PRIM_BASE *pP = (PRIM_BASE *)pOt;
                STRIP_XYZ *pStrip;
                unsigned long d0, d1;
                unsigned int w0, w1, Num;
                d0 = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
                Num = (Attr >> 19) & 0x7f;
                w1 = pP->mRgba;
                pStrip = (STRIP_XYZ *)(pOt + 4);
                w0 = 0x10;
                pMem[0].I64[0] = d0;
                pMem[0].I16[4] = w0;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I32[2] = w1;
                pMem[2].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 2);
                pMem[2].I16[4] = 0xf5;
                pMem += 3;
                do {
                    d1 = pStrip->mXyz;
                    pMem->I64[0] = d1;
                    pStrip++;
                    pMem++;
                } while (--Num);
                break;
            }
            case 27:
            case 28: {
                PRIM_BASE *pP = (PRIM_BASE *)pOt;
                STRIP_XYZ_RGB *pStrip = (STRIP_XYZ_RGB *)(pOt + 4);
                unsigned long d0;
                unsigned int w0;
                unsigned int Num;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
                pMem[0].I16[4] = 0xf0;
                pMem[1].I64[0] = Attr & 0x7ff;
                Num = (Attr >> 19) & 0x7f;
                pMem[2].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 2);
                pMem[2].I16[4] = 0x51;
                pMem += 3;
                do {
                    w0 = pStrip->mRgba;
                    d0 = pStrip->mXyz;
                    pMem->I32[0] = w0;
                    pMem->I64[1] = d0;
                    pStrip++;
                    pMem++;
                } while (--Num);
                break;
            }
            case 25: {
                PRIM_BASE_FT *pP = (PRIM_BASE_FT *)pOt;
                STRIP_XYZ_UV *pStrip;
                unsigned long d0;
                unsigned int w0;
                unsigned int Num;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 3);
                pMem[0].I16[4] = ((Attr >> 5) & 0x10) | 0x160;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                pStrip = (STRIP_XYZ_UV *)(pOt + 6);
                Num = (Attr >> 19) & 0x7f;
                pMem[2].I32[0] = pP->mRgba;
                pMem[3].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 2);
                pMem[3].I16[4] = 0x53;
                pMem += 4;
                do {
                    w0 = pStrip->mUv;
                    d0 = pStrip->mXyz;
                    pMem->I32[0] = w0;
                    pMem->I64[1] = d0;
                    pStrip++;
                    pMem++;
                } while (--Num);
                break;
            }
            case 26: {
                PRIM_BASE_FT *pP = (PRIM_BASE_FT *)pOt;
                STRIP_XYZ_ST *pStrip;
                unsigned long d0;
                unsigned long d1;
                unsigned int w0;
                unsigned int Num;
                unsigned int Rgba;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
                pMem[0].I16[4] = ((Attr >> 5) & 0x10) | 0x60;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                Num = ((Attr >> 19) & 0x7f) >> 1;
                pMem[2].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 4);
                pMem[2].I16[4] = 0xf521;
                pStrip = (STRIP_XYZ_ST *)(pOt + 6);
                Rgba = pP->mRgba;
                pMem += 3;
                do {
                    w0 = pStrip->mQ;
                    d0 = pStrip->mSt;
                    d1 = pStrip->mXyz;
                    pMem[0].I32[0] = Rgba;
                    pMem[0].I32[1] = w0;
                    pMem[0].I64[1] = d0;
                    pMem[1].I64[0] = d1;
                    pStrip++;
                    pMem += 2;
                } while (--Num);
                break;
            }
            case 29: {
                PRIM_BASE_FT *pP = (PRIM_BASE_FT *)pOt;
                STRIP_XYZ_RGB_UV *pStrip;
                DWORD *pMem64;
                unsigned long d0;
                unsigned int w0;
                unsigned int w1;
                unsigned int Num;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
                pMem[0].I16[4] = ((Attr >> 5) & 0x10) | 0x60;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                Num = ((Attr >> 19) & 0x7f) >> 1;
                pMem[2].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 3);
                pMem[2].I16[4] = 0x513;
                pMem += 3;
                pStrip = (STRIP_XYZ_RGB_UV *)(pOt + 6);
                pMem64 = (DWORD *)pMem;
                do {
                    w0 = pStrip->mUv;
                    w1 = pStrip->mRgba;
                    d0 = pStrip->mXyz;
                    *(unsigned int *)&pMem64[0] = w0;
                    *(unsigned int *)&pMem64[1] = w1;
                    pMem64[2] = d0;
                    pStrip++;
                    pMem64 += 3;
                } while (--Num);
                pMem = (QWORD *)(((int)pMem64 + 15) & ~15);
                break;
            }
            case 30: {
                PRIM_BASE_FT *pP = (PRIM_BASE_FT *)pOt;
                STRIP_XYZ_RGB_ST *pStrip;
                DWORD *pMem64;
                unsigned long d0;
                unsigned long d1;
                unsigned long d2;
                unsigned int Num;
                pMem[0].I64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
                pMem[0].I16[4] = ((Attr >> 5) & 0x10) | 0x60;
                pMem[1].I64[0] = Attr & 0x7ff;
                pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mPix, pP->mClut);
                Num = ((Attr >> 19) & 0x7f) >> 1;
                pMem[2].I64[0] = SCE_GIF_SET_TAG(Num, 1, 0, 0, 1, 3);
                pMem[2].I16[4] = 0x521;
                pMem += 3;
                pStrip = (STRIP_XYZ_RGB_ST *)(pOt + 6);
                pMem64 = (DWORD *)pMem;
                do {
                    d0 = pStrip->mRgbaq;
                    d1 = pStrip->mSt;
                    d2 = pStrip->mXyz;
                    pMem64[0] = d0;
                    pMem64[1] = d1;
                    pMem64[2] = d2;
                    pStrip++;
                    pMem64 += 3;
                } while (--Num);
                pMem = (QWORD *)(((int)pMem64 + 15) & ~15);
                break;
            }
            default:
                pMem = DAT_00427490[Attr >> 26](pOt, pMem);
                break;
            }
            Tag &= 0x7fffffff;
        }
        if (!Tag) break;
        pOt = (unsigned int *)Tag;
    }
    Dma_tag_packing(pMem, pMem_head, pMem);
    pMem->I64[0] = 0x70000000;
    pMem->I32[2] = 0;
    pMem->I32[3] = 0;
    pMem++;
    return pMem;
}

#endif
