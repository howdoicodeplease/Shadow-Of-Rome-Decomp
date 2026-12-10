// Recovered from c_anm_spr.cpp: Spr_trans_sub at 0x335b90, 968 bytes.
// clean C

// Spr_trans_sub at 0x335b90 (c_anm_spr.cpp)
// Queues one textured quad: a texflush register packet, the POLY_FT4_UV
// with its blend mode, uvs (flipped for negative scales) and corners, then
// a CLAMP packet limiting sampling to the sprite's texture rectangle.

#ifndef RECOVERED_SPR_TRANS_SUB_CPP
#define RECOVERED_SPR_TRANS_SUB_CPP

class classTEX_HANDLE;

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

struct REG {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned long mData;        // +0x8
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

extern classPRIM_OT DAT_004f0800;
extern void *DAT_004ecd3c;

void Spr_trans_sub(classTEX_HANDLE *pTex, unsigned char tex_id, unsigned char clut_id,
                   int x0, int y0, int z0, int x1, int y1, int z1,
                   int x2, int y2, int z2, int x3, int y3, int z3,
                   unsigned short u, unsigned short v, unsigned short w, unsigned short h,
                   int sx, int sy, unsigned char abr, unsigned int rgba, int ot)
{
    POLY_FT4_UV *pPrim;

    if (!pTex) {
        return;
    }
    {
        REG *pReg = (REG *)DAT_004ecd3c;
        pReg->mTag = 0x80000000;
        pReg->mAttr = 0x4100009;
        pReg->mData = 5;
        DAT_004f0800.entry(pReg, ot);
        DAT_004ecd3c = pReg + 1;
    }
    pPrim = (POLY_FT4_UV *)DAT_004ecd3c;
    pPrim->mTag = 0x80000000;
    pPrim->mAttr = 0x44380354;
    pPrim->mpTex = pTex;
    pPrim->mPix = tex_id;
    pPrim->mClut = clut_id;
    pPrim->mRgba = rgba;
    switch (abr & 3) {
    case 0:
        pPrim->mAttr |= 0x22000;
        pPrim->mFix = 128;
        break;
    case 1:
        pPrim->mAttr |= 0x44000;
        pPrim->mFix = 128;
        break;
    case 2:
        pPrim->mAttr |= 0x42000;
        pPrim->mFix = 128;
        break;
    case 3:
        pPrim->mAttr |= 0x12000;
        pPrim->mFix = 64;
        break;
    }
    *(unsigned int *)&pPrim->mUv0 = u | (v << 16);
    *(unsigned int *)&pPrim->mUv1 = (u + w) | (v << 16);
    *(unsigned int *)&pPrim->mUv2 = u | ((v + h) << 16);
    *(unsigned int *)&pPrim->mUv3 = (u + w) | ((v + h) << 16);
    pPrim->mXyz0.xy = ((x0 + 0x7000) & 0xffff) | ((y0 + 0x7900) << 16);
    pPrim->mXyz0.z = z0;
    pPrim->mXyz1.xy = ((x1 + 0x7000) & 0xffff) | ((y1 + 0x7900) << 16);
    pPrim->mXyz1.z = z1;
    pPrim->mXyz2.xy = ((x2 + 0x7000) & 0xffff) | ((y2 + 0x7900) << 16);
    pPrim->mXyz2.z = z2;
    pPrim->mXyz3.xy = ((x3 + 0x7000) & 0xffff) | ((y3 + 0x7900) << 16);
    pPrim->mXyz3.z = z3;
    if (sx < 0) {
        pPrim->mUv3.u = pPrim->mUv0.u;
        pPrim->mUv0.u = pPrim->mUv2.u = pPrim->mUv1.u;
        pPrim->mUv1.u = pPrim->mUv3.u;
    }
    if (sy < 0) {
        pPrim->mUv3.v = pPrim->mUv0.v;
        pPrim->mUv0.v = pPrim->mUv1.v = pPrim->mUv2.v;
        pPrim->mUv2.v = pPrim->mUv3.v;
    }
    DAT_004f0800.entry(pPrim, ot);
    DAT_004ecd3c = pPrim + 1;
    {
        REG *pReg = (REG *)DAT_004ecd3c;
        unsigned short minu;
        unsigned short maxu;
        unsigned short minv;
        unsigned short maxv;

        if (u <= u + w) {
            minu = u >> 4;
            maxu = (u + w) >> 4;
        } else {
            maxu = u >> 4;
            minu = (u + w) >> 4;
        }
        if (v <= v + h) {
            minv = v >> 4;
            maxv = (v + h) >> 4;
        } else {
            maxv = v >> 4;
            minv = (v + h) >> 4;
        }
        pReg->mTag = 0x80000000;
        pReg->mAttr = 0x4100009;
        pReg->mData = (unsigned long)minu << 4 | 10 | (unsigned long)maxu << 14 | (unsigned long)minv << 24 | (unsigned long)maxv << 34;
        DAT_004f0800.entry(pReg, ot);
        DAT_004ecd3c = pReg + 1;
    }
}

#endif
