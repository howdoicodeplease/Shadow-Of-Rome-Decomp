// Recovered from c_scrblood.cpp: draw at 0x384880, 516 bytes.
// blood smear view clip and DMA entry

// Recovered from c_scrblood.cpp: classSCR_BLOOD::draw at 0x384880, 516 bytes.
// Each frame: point this buffer's DMA tag at the shared packet header, then
// for every blood smear test its bounding sphere against the view volume
// (fully outside, or crossing the clip planes) and pick the GIF tag for
// its packet before handing the chain to classMD_SYS::entry.

#ifndef RECOVERED_DRAW_CPP
#define RECOVERED_DRAW_CPP

#include "include/vu0.h"

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

class classMD_SYS;

struct _SCRB_P_WK {
    _SCRB_P_WK *next;               // +0x00
    unsigned char _pad_4[0x16 - 0x4];
    unsigned short flag;            // +0x16
    unsigned char _pad_18[0x20 - 0x18];
    float sphere[4];                // +0x20
    QWORD pkt[2][7];                // +0x30
};

struct PKT_HEAD {
    unsigned char _pad_0[0x20];
    QWORD tag[19];                  // +0x20
};

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mWb_id;           // +0xa
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *pParts_top;         // +0x30
    int parts_num;                  // +0x34
    int draw_flag;                  // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    QWORD buf[2][15];               // +0x50
    unsigned char _pad_230[0x260 - 0x230];
    QWORD end[1][4];                // +0x260, indexed by wb
    unsigned char _pad_2a0[0x2b0 - 0x2a0];
    unsigned char wb;               // +0x2b0
    void draw(void);
};

extern float DAT_004d3ab0[4][4];
extern classMD_SYS DAT_004d3b70;
extern classSYSTEM DAT_004ea140;
extern PKT_HEAD DAT_004d3610[];
extern QWORD DAT_0040c4e0;
extern QWORD DAT_0040c4f0;

extern "C" void entry(classMD_SYS *, QWORD *, QWORD *, unsigned int);

void classSCR_BLOOD::draw(void)
{
    _SCRB_P_WK *pParts;
    QWORD *pBuf;
    int i;

    if (draw_flag) {
        pParts = pParts_top;
        pBuf = &buf[wb][8];
        pBuf->I64[0] = ((unsigned long)(unsigned int)&DAT_004d3610[DAT_004ea140.mWb_id].tag[0] & 0xfffffff) << 32 | 0x30000008;
        for (i = 0; i < parts_num; i++) {
            pBuf = &pParts->pkt[wb][0];
            if (Vu0ViewClipFlag(DAT_004d3ab0, pParts->sphere) & 0xf0) {
                pParts->flag |= 1;
                pBuf[0].I64[0] = pBuf[6].I64[0];
            } else {
                pParts->flag &= ~1;
                if (!(Vu0ViewClipFlagNeg(DAT_004d3ab0, pParts->sphere) & 0xf0)) {
                    pParts->flag &= ~2;
                    pBuf[0].I64[0] = DAT_0040c4e0.I64[0];
                } else {
                    pParts->flag |= 2;
                    pBuf[0].I64[0] = DAT_0040c4f0.I64[0];
                }
            }
            if (pParts->next) pParts = pParts->next;
        }
        entry(&DAT_004d3b70, &buf[wb][0], &end[wb][0], 12);
    }
}

#endif
