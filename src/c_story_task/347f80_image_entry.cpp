// Recovered from c_story_task.cpp: image_entry at 0x347f80, 472 bytes.
// group3 clean C

#ifndef RECOVERED_IMAGE_ENTRY_CPP
#define RECOVERED_IMAGE_ENTRY_CPP

// classSTORY_TASK::image_entry at 0x347f80 (c_story_task.cpp).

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

class classTEX_HANDLE;

class classPRIM_OT {
public:
    void entry(void *pPrim, unsigned int z);
};

struct IMG_Z_TBL {
    unsigned int mZ;
    unsigned int mOt;
};

class classSTORY_TASK {
public:
    void image_entry(classTEX_HANDLE * phTex, unsigned short sx, unsigned short sy, unsigned short w, unsigned short h, unsigned char alpha, int prio, unsigned int a_reg);
};

extern POLY_FT4_UV *DAT_004ecd3c __attribute__((section(".bss")));
extern IMG_Z_TBL DAT_004a1580[] __attribute__((section(".data")));
extern classPRIM_OT DAT_004f07f0 __attribute__((section(".bss")));

#define XY(x, y) ((unsigned short)((x) + 0x7000) | ((y) + 0x7900) << 16)
#define UV(u, v) ((u) | (v) << 16)

void classSTORY_TASK::image_entry(classTEX_HANDLE * phTex, unsigned short sx, unsigned short sy, unsigned short w, unsigned short h, unsigned char alpha, int prio, unsigned int a_reg)
{
    unsigned int Alpha_reg[2] = {0x48, 0x44};
    POLY_FT4_UV *pPrim;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    unsigned short u1;
    unsigned short v1;
    unsigned int z;

    pPrim = DAT_004ecd3c;
    y0 = sy >> 1;
    x1 = sx + (w << 4);
    y1 = y0 + (h << 4) / 2;
    u1 = w << 4;
    v1 = h << 4;
    z = DAT_004a1580[prio].mZ;
    if (pPrim) {
        if (alpha < 128) {
            pPrim->mTag = 0x80000000;
            pPrim->mAttr = 0x44380154;
            pPrim->mAttr |= (Alpha_reg[a_reg] & 0xff) << 11;
            pPrim->mFix = Alpha_reg[a_reg] >> 8;
            pPrim->mRgba = alpha << 24 | 0x808080;
        } else {
            pPrim->mTag = 0x80000000;
            pPrim->mAttr = 0x44380314;
            pPrim->mRgba = alpha | alpha << 8 | alpha << 16 | 0x80000000;
        }
        pPrim->mTex = (unsigned int)phTex;
        pPrim->mTw = 0;
        pPrim->mTh = 0;
        pPrim->mXy0 = XY(sx, y0);
        pPrim->mZ0 = z;
        pPrim->mXy1 = XY(x1, y0);
        pPrim->mZ1 = z;
        pPrim->mXy2 = XY(sx, y1);
        pPrim->mZ2 = z;
        pPrim->mXy3 = XY(x1, y1);
        pPrim->mZ3 = z;
        pPrim->mUv0 = UV(0, 0);
        pPrim->mUv1 = UV(u1, 0);
        pPrim->mUv2 = UV(0, v1);
        pPrim->mUv3 = UV(u1, v1);
        DAT_004f07f0.entry(pPrim, DAT_004a1580[prio].mOt);
        pPrim++;
        DAT_004ecd3c = pPrim;
    }
}

#endif
