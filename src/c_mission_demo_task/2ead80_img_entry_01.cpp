// Recovered from c_mission_demo_task.cpp: img_entry_01 at 0x2ead80, 824 bytes.
// img_entry_01: Vu0IntToFloat(-mH), Vu0FloatToInt(fv[0]) twice, XY with & 0xffff, Xy0/Uv0 high half first

#ifndef RECOVERED_IMG_ENTRY_01_CPP
#define RECOVERED_IMG_ENTRY_01_CPP

#include "include/vu0.h"

struct POLY_FT4_UV {
    unsigned int mTag;              // +0x00
    unsigned int mAttr;             // +0x04
    unsigned int mRgba;             // +0x08
    unsigned char _pad_c[3];
    unsigned char mFix;             // +0x0f
    unsigned int mTex;              // +0x10
    unsigned short mTw;             // +0x14
    unsigned short mTh;             // +0x16
    unsigned int mUv0;              // +0x18
    unsigned int mUv1;              // +0x1c
    unsigned int mXy0;              // +0x20
    unsigned int mZ0;               // +0x24
    unsigned int mXy1;              // +0x28
    unsigned int mZ1;               // +0x2c
    unsigned int mUv2;              // +0x30
    unsigned int mUv3;              // +0x34
    unsigned int mXy2;              // +0x38
    unsigned int mZ2;               // +0x3c
    unsigned int mXy3;              // +0x40
    unsigned int mZ3;               // +0x44
};

struct MISSION_DEMO_POS {
    unsigned char _pad_0[2];
    unsigned char mTw;              // +0x2
    unsigned char mTh;              // +0x3
    short mX;                       // +0x4
    short mY;                       // +0x6
    short mU;                       // +0x8
    short mV;                       // +0xa
    unsigned short mW;              // +0xc
    unsigned short mH;              // +0xe
};

class classPRIM_OT {
public:
    void entry(void *pPrim, unsigned int z);
};

struct IMG_Z_TBL {
    unsigned int mZ;
    unsigned int mOt;
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char mNo;              // +0x03
    short mRot;                     // +0x04
    unsigned char _pad_6[2];
    int mScroll;                    // +0x08
    int mScroll_y;                  // +0x0c
    short mU;                       // +0x10
    short mV;                       // +0x12
    unsigned short mW;              // +0x14
    unsigned short mH;              // +0x16
    unsigned short mAlpha;          // +0x18
    unsigned char _pad_1a[0x20 - 0x1a];
    unsigned int mTex;              // +0x20
    MISSION_DEMO_POS *mpPos;        // +0x24
    void img_entry_01(unsigned char);
};

void Clear_mem(unsigned int *, unsigned int *);
void Vu0_make_matrix_Z(float (*)[4], short);

extern POLY_FT4_UV *DAT_004ecd3c;
extern IMG_Z_TBL DAT_004a0930[];
extern classPRIM_OT DAT_004f07f0;

#define XY(x, y) ((((x) + 0x7000) & 0xffff) | ((y) + 0x7900) << 16)
#define UV(u, v) ((u) | (v) << 16)

static inline int SUBS(int a, short b)
{
    return a - b;
}

static inline int ADDS(short a, short b)
{
    return a + b;
}

void classMISSION_DEMO_IMAGE::img_entry_01(unsigned char)
{
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    unsigned short u0;
    unsigned short v0;
    unsigned short u1;
    unsigned short v1;
    unsigned int z;
    sceVu0FVECTOR fv;
    sceVu0FMATRIX mat;
    POLY_FT4_UV *pPrim;

    x0 = mScroll;
    y0 = mScroll_y;
    x1 = mScroll + mW - mU;
    y1 = mScroll_y + ((mH - mV) >> 1);
    u0 = mpPos->mU + mU;
    v0 = mpPos->mV + mV;
    u1 = mpPos->mU + mW;
    v1 = mpPos->mV + mH;
    z = DAT_004a0930[mNo].mZ;
    Clear_mem((unsigned int *)fv, (unsigned int *)(fv + 4));
    Vu0_make_matrix_Z(mat, mRot);
    fv[1] = Vu0IntToFloat(-mH);
    sceVu0ApplyMatrix(fv, mat, fv);
    pPrim = DAT_004ecd3c;
    if (mAlpha < 0x8000) {
        pPrim->mTag = 0x80000000;
        pPrim->mAttr = 0x44380154;
        pPrim->mAttr |= 0x24000;
        pPrim->mFix = 0;
        pPrim->mRgba = (mAlpha >> 8) << 24 | 0x808080;
    } else {
        pPrim->mTag = 0x80000000;
        pPrim->mAttr = 0x44380314;
        pPrim->mRgba = (mAlpha >> 8) | (mAlpha >> 8) << 8 | (mAlpha >> 8) << 16 | 0x80000000;
    }
    pPrim->mTex = mTex;
    pPrim->mTw = mpPos->mTw;
    pPrim->mTh = mpPos->mTh;
    pPrim->mXy0 = (y0 + 0x7900) << 16 | ((x0 + Vu0FloatToInt(fv[0]) + 0x7000) & 0xffff);
    pPrim->mZ0 = z;
    pPrim->mXy1 = XY(x1, y0);
    pPrim->mZ1 = z;
    pPrim->mXy2 = XY(x0, y1);
    pPrim->mZ2 = z;
    pPrim->mXy3 = XY(x1, y1);
    pPrim->mZ3 = z;
    pPrim->mUv0 = v0 << 16 | (u0 + Vu0FloatToInt(fv[0]));
    pPrim->mUv1 = UV(u1, v0);
    pPrim->mUv2 = UV(u0, v1);
    pPrim->mUv3 = UV(u1, v1);
    DAT_004f07f0.entry(pPrim, DAT_004a0930[mNo].mOt);
    pPrim++;
    DAT_004ecd3c = pPrim;
}

#endif
