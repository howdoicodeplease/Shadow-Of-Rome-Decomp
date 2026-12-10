// Recovered from c_prim.cpp: CreatPacketGt4St at 0x1336c0, 236 bytes.
// small thread: CreatPacketGt4St

#ifndef RECOVERED_CREATPACKETGT4ST_CPP
#define RECOVERED_CREATPACKETGT4ST_CPP

// CreatPacketGt4St  0x1336c0  (236 bytes)  from c_prim.cpp
// Writes a textured Gouraud quad packet: the GIF tag (with the alpha bit
// taken from the primitive's attribute), the PRIM register, the TEX0 of
// its texture, then the four colour/uv/xyz entries copied from the
// primitive. Returns the next free quadword.

class classTEX_HANDLE;

struct QWORD {
    unsigned long I64[2];
};

struct POLY_GT4_ST {
    unsigned char _pad_0[4];
    unsigned int mAttr;          // +0x4
    unsigned char _pad_8[8];
    classTEX_HANDLE *mpTex;      // +0x10
    unsigned short mTex_no;      // +0x14
    unsigned short mClut_no;     // +0x16
    unsigned long mData[12];     // +0x18
};

unsigned long get_tex0(classTEX_HANDLE *, unsigned int, unsigned int);

QWORD *CreatPacketGt4St(unsigned int *pOt, QWORD *pMem)
{
    POLY_GT4_ST *pP;
    unsigned int Attr;
    unsigned long d0;
    unsigned long d1;
    unsigned long d2;
    unsigned long d3;

    pP = (POLY_GT4_ST *)pOt;
    Attr = pP->mAttr;
    pMem[0].I64[0] = 0xe400000000008001;
    ((unsigned int *)pMem)[2] = ((Attr >> 5) & 0x10) | 0x42142160;
    ((unsigned int *)pMem)[3] = 0x421421;
    pMem[1].I64[0] = Attr & 0x7ff;
    pMem[1].I64[1] = get_tex0(pP->mpTex, pP->mTex_no, pP->mClut_no);
    d0 = pP->mData[0];
    d1 = pP->mData[1];
    d2 = pP->mData[2];
    d3 = pP->mData[3];
    pMem[2].I64[0] = d0;
    pMem[2].I64[1] = d1;
    pMem[3].I64[0] = d2;
    pMem[3].I64[1] = d3;
    d0 = pP->mData[4];
    d1 = pP->mData[5];
    d2 = pP->mData[6];
    d3 = pP->mData[7];
    pMem[4].I64[0] = d0;
    pMem[4].I64[1] = d1;
    pMem[5].I64[0] = d2;
    pMem[5].I64[1] = d3;
    d0 = pP->mData[8];
    d1 = pP->mData[9];
    d2 = pP->mData[10];
    d3 = pP->mData[11];
    pMem[6].I64[0] = d0;
    pMem[6].I64[1] = d1;
    pMem[7].I64[0] = d2;
    pMem[7].I64[1] = d3;
    return pMem + 8;
}

#endif
