// Recovered from c_saveload.cpp: disp_sub at 0x33ca60, 476 bytes.
// big10 clean C

#ifndef RECOVERED_DISP_SUB_CPP
#define RECOVERED_DISP_SUB_CPP

// classSAVELOAD::disp_sub  0x33ca60  (476 bytes)
// from c_saveload.cpp.  Draws entry tbl_no of the save/load sprite table
// (type 8 only) as one textured sprite, moved by off_x/off_y.

class classPRIM_OT;
class classSYSTEM;
class classTEX_HANDLE;

struct SAVELOAD_SPR_INFO {
    unsigned short mTex;           // +0x0
    unsigned char mType;           // +0x2
    unsigned char mAbe;            // +0x3
    short mX;                      // +0x4
    short mY;                      // +0x6
    unsigned short mZ;             // +0x8
    short mU;                      // +0xa
    short mV;                      // +0xc
    short mW;                      // +0xe
    short mH;                      // +0x10
    unsigned char mR;              // +0x12
    unsigned char mG;              // +0x13
    unsigned char mB;              // +0x14
    unsigned char mA;              // +0x15
};

struct SPRT_UV {
    unsigned int mTag0;             // +0x00
    unsigned int mTag1;             // +0x04
    unsigned int mRgba;             // +0x08
    unsigned char _pad_c[3];
    unsigned char mF;               // +0x0f
    classTEX_HANDLE *mpTex;         // +0x10
    short mU;                       // +0x14
    short mV;                       // +0x16
    unsigned int mUv0;              // +0x18
    unsigned int mUv1;              // +0x1c
    unsigned int mXy;               // +0x20
    unsigned int mZ;                // +0x24
    unsigned int mWh;               // +0x28
    unsigned int _pad_2c;
};

class classSAVELOAD {
public:
    unsigned char _pad_0[0x1c];
    classTEX_HANDLE *mpTex[1];      // +0x1c
    void disp_sub(unsigned int tbl_no, int off_x, int off_y);
};

extern SAVELOAD_SPR_INFO DAT_0046f5b0[];
extern int DAT_004ea140 __attribute__((section(".data")));
extern int DAT_004f0800 __attribute__((section(".data")));

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

static inline int iabs(int a) { if (a < 0) a = -a; return a; }

void classSAVELOAD::disp_sub(unsigned int tbl_no, int off_x, int off_y)
{
    SAVELOAD_SPR_INFO *pSi;
    SPRT_UV *pSpr;

    pSi = &DAT_0046f5b0[tbl_no];
    switch (pSi->mType) {
    case 8:
    pSpr = (SPRT_UV *)packet_malloc((classSYSTEM *)&DAT_004ea140, 48);
    if (!pSpr)
        break;
    pSpr->mTag0 = 0x80000000;
    {
        unsigned int prim = (pSi->mAbe ? 64 : 0) | 0x116;
        pSpr->mTag1 = prim | 0x20280000;
    }
    pSpr->mpTex = mpTex[pSi->mTex];
    pSpr->mU = 0;
    pSpr->mV = 0;
    pSpr->mXy = (((pSi->mX + off_x + 1792) << 4) & 0xffff) | ((pSi->mY + off_y + 3872) << 19);
    pSpr->mZ = pSi->mZ;
    {
        int h = iabs(pSi->mH);
        int w = iabs(pSi->mW);
        pSpr->mWh = (w << 4) | (h << 20);
    }
    pSpr->mUv0 = (pSi->mU << 4) | (pSi->mV << 20);
    pSpr->mUv1 = ((pSi->mU + pSi->mW) << 4) | ((pSi->mV + pSi->mH) << 20);
    pSpr->mRgba = pSi->mR | (pSi->mG << 8) | (pSi->mB << 16) | (pSi->mA << 24);
    if (pSi->mAbe)
        pSpr->mTag1 |= 0x22000;
    pSpr->mF = pSi->mA;
    entry((classPRIM_OT *)&DAT_004f0800, pSpr, 0);
    }
}

#endif
