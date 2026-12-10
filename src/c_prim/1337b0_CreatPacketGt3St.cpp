// Recovered from c_prim.cpp: CreatPacketGt3St at 0x1337b0, 208 bytes.
// big10 clean C

// Recovered from c_prim.cpp: CreatPacketGt3St at 0x1337b0.
// Writes a textured Gouraud triangle packet: the GIF tag (with the alpha
// bit taken from the primitive's attribute), the PRIM register, the TEX0 of
// its texture, then the three ST/RGBAQ/XYZ entries copied from the
// primitive. Returns the next free quadword.

#ifndef RECOVERED_CREATPACKETGT3ST_CPP
#define RECOVERED_CREATPACKETGT3ST_CPP

class classTEX_HANDLE;

struct QWORD {
    unsigned long I64[2];
};

struct POLY_GT3_ST {
    unsigned char _pad_0[4];
    unsigned int mAttr;          // +0x4
    unsigned char _pad_8[8];
    classTEX_HANDLE *mpTex;      // +0x10
    unsigned short mTex_no;      // +0x14
    unsigned short mClut_no;     // +0x16
    unsigned long mData[9];      // +0x18
};

unsigned long get_tex0(classTEX_HANDLE *, unsigned int, unsigned int);

QWORD *CreatPacketGt3St(unsigned int *pOt, QWORD *pMem)
{
    POLY_GT3_ST *pP;
    unsigned int Attr;
    unsigned long d1;
    unsigned long d2;
    unsigned long d3;
    unsigned long d4;

    pP = (POLY_GT3_ST *)pOt;
    Attr = pP->mAttr;
    pMem[0].I64[0] = 0xb400000000008001;
    ((unsigned int *)pMem)[2] = ((Attr >> 5) & 0x10) | 0x42142160;
    ((unsigned int *)pMem)[3] = 0x421;
    pMem[1].I64[0] = Attr & 0x7ff;
    pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mTex_no, pP->mClut_no);
    d1 = pP->mData[1];
    d2 = pP->mData[2];
    d3 = pP->mData[7];
    pMem[2].I64[0] = pP->mData[0];
    pMem[2].I64[1] = d1;
    pMem[3].I64[0] = d2;
    pMem[3].I64[1] = d3;
    d1 = pP->mData[4];
    d2 = pP->mData[8];
    d3 = pP->mData[5];
    d4 = pP->mData[6];
    pMem[4].I64[0] = pP->mData[3];
    pMem[4].I64[1] = d1;
    pMem[5].I64[0] = d2;
    pMem[5].I64[1] = d3;
    pMem[6].I64[0] = d4;
    return pMem + 7;
}

#endif
