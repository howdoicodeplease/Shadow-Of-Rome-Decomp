// Recovered from c_scrblood.cpp: make_chank_tag at 0x3841c0, 324 bytes.
// Fable clean C

#ifndef RECOVERED_MAKE_CHANK_TAG_CPP
#define RECOVERED_MAKE_CHANK_TAG_CPP

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };
struct SCRB_TAG {
    unsigned long d0;               // +0x00
    unsigned int w2;                // +0x08
    unsigned int w3;                // +0x0c
    unsigned long d2;               // +0x10
    unsigned int w6;                // +0x18
    unsigned int w7;                // +0x1c
};

struct _SCRB_C_WK {
    unsigned int m0;                // +0x00
    unsigned int m4;                // +0x04
    unsigned char _pad_8[8];
    unsigned char mBuf0[0x100 - 0x10];      // +0x10
    unsigned char mBuf1[0x150 - 0x100];     // +0x100
    unsigned char mBuf2[0x1a0 - 0x150];     // +0x150
    unsigned char mTag[2][112];             // +0x1a0
};

struct _SCRB_P_WK;

class classSCR_BLOOD {
public:
    void make_chank_tag(_SCRB_C_WK *pChank, _SCRB_P_WK *pParts);
};

#define ADR(p) (((unsigned long)(p) & 0xfffffff) << 32)

void classSCR_BLOOD::make_chank_tag(_SCRB_C_WK *pChank, _SCRB_P_WK *pParts)
{
    QWORD *pBuf;
    int i;

    pChank->m0 = 0;
    pChank->m4 = 0;
    for (i = 0; i < 2; i++) {
        pBuf = (QWORD *)pChank->mTag[i];
        pBuf->I64[0] = 0x10000002;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0;
        pBuf++;
        pBuf->I32[0] = 0x20000000;
        pBuf->I32[1] = 0;
        pBuf->I32[2] = 0x1000404;
        pBuf->I32[3] = 0x6c018000;
        pBuf++;
        pBuf->I64[0] = (unsigned long)0x30000000 << 32 | 0x8004;
        pBuf->I64[1] = 1042;
        pBuf++;
        pBuf->I64[0] = ADR(pChank->mBuf2) | 0x30000005;
        pBuf->I32[2] = 0x1000104;
        pBuf->I32[3] = 0x6e14c004;
        pBuf++;
        pBuf->I64[0] = ADR(pChank->mBuf0) | 0x3000000f;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0x78148001;
        pBuf++;
        pBuf->I64[0] = ADR(pChank->mBuf1) | 0x30000005;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0x6514c003;
        pBuf++;
        pBuf->I64[0] = 0x60000000;
        pBuf->I32[2] = 0x17000000;
        pBuf->I32[3] = 0x1000404;
    }
}

#endif
