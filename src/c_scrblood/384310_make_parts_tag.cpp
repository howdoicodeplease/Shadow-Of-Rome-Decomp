// Recovered from c_scrblood.cpp: make_parts_tag at 0x384310, 224 bytes.
// fable clean C (3.0b50)

#ifndef RECOVERED_MAKE_PARTS_TAG_CPP
#define RECOVERED_MAKE_PARTS_TAG_CPP

// classSCR_BLOOD::make_parts_tag  0x384310  (224 bytes)  from c_scrblood.cpp
// Builds one blood smear's DMA packet for buffer wb_id: the GIF tag, a
// ref tag to the smear's vertex data, the fixed register settings, and an
// end tag that chains back to this object's per-buffer tail.

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

struct SCRB_VTX {
    unsigned char _pad_0[0x1a0];
    QWORD data[2][7]; // +0x1a0
};

struct _SCRB_P_WK {
    _SCRB_P_WK *next;  // +0x00
    SCRB_VTX *pVtx;    // +0x04
    unsigned char _pad_8[0x10 - 0x8];
    unsigned long *pReg; // +0x10
    unsigned char _pad_14[0x30 - 0x14];
    QWORD pkt[2][7];   // +0x30
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x230];
    QWORD tail[2][4]; // +0x230
    void make_parts_tag(_SCRB_P_WK *pParts, unsigned char wb_id);
};

extern QWORD DAT_0040c4e0;

void classSCR_BLOOD::make_parts_tag(_SCRB_P_WK *pParts, unsigned char wb_id)
{
    QWORD *pBuf = &pParts->pkt[wb_id][0];

    pBuf->I64[0] = DAT_0040c4e0.I64[0];
    pBuf->I64[1] = 0;
    pBuf++;
    pBuf->I64[0] = ((unsigned long)(unsigned int)&pParts->pVtx->data[wb_id][0] & 0xfffffff) << 32 | 0x50000004;
    pBuf->I32[2] = 0x10000000;
    pBuf->I32[3] = 0x50000004;
    pBuf++;
    pBuf->I64[0] = 0x1000000000008003;
    pBuf->I64[1] = 14;
    pBuf++;
    pBuf->I64[0] = *pParts->pReg;
    pBuf->I64[1] = 6;
    pBuf++;
    pBuf->I64[0] = 0;
    pBuf->I64[1] = 52;
    pBuf++;
    pBuf->I64[0] = 864;
    pBuf->I64[1] = 20;
    pBuf++;
    pBuf->I64[0] = ((unsigned long)(unsigned int)&tail[wb_id][0] & 0xfffffff) << 32 | 0x20000000;
    pBuf->I32[2] = 0;
    pBuf->I32[3] = 0;
}

#endif
