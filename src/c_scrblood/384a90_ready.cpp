// Recovered from c_scrblood.cpp: ready at 0x384a90, 400 bytes.
// group3 clean C

#ifndef RECOVERED_READY_CPP
#define RECOVERED_READY_CPP

// classSCR_BLOOD::ready at 0x384a90 (c_scrblood.cpp).

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

struct _SCRB_C_WK {
    _SCRB_C_WK *next;               // +0x00
    unsigned int m4;                // +0x04
    unsigned char _pad_8[8];
    unsigned char mBuf0[0x100 - 0x10];      // +0x10
    unsigned char mBuf1[0x150 - 0x100];     // +0x100
    unsigned char mBuf2[0x1a0 - 0x150];     // +0x150
    QWORD mTag[2][7];                       // +0x1a0
};

struct _SCRB_P_WK {
    _SCRB_P_WK *next;               // +0x00
    unsigned char _pad_4[4];
    _SCRB_C_WK *pChank[2];          // +0x08
    unsigned char _pad_10[8];
    int num;                        // +0x18
    unsigned char _pad_1c[0x30 - 0x1c];
    QWORD pkt[2][7];                // +0x30
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *pParts_top;         // +0x30
    int parts_num;                  // +0x34
    unsigned char _pad_38[0x2b0 - 0x38];
    unsigned char wb;               // +0x2b0
    unsigned char ready_flag;       // +0x2b1
    void ready(void);
};

#define ADR(p) (((unsigned long)(p) & 0xfffffff) << 32)

void classSCR_BLOOD::ready(void)
{
    QWORD *pBuf;
    _SCRB_P_WK *pParts;
    _SCRB_C_WK *pChank0;
    _SCRB_C_WK *pChank1;
    int i;

    wb ^= 1;
    if (ready_flag & 1) {
        pParts = pParts_top;
        for (i = 0; i < parts_num; i++) {
            pChank0 = pParts->pChank[wb];
            pChank1 = pParts->pChank[wb ^ 1];
            for (;;) {
                pBuf = &pChank0->mTag[wb][2];
                if (pChank0 == pChank1) {
                    break;
                }
                pBuf[0].I64[0] = (unsigned long)0x30000000 << 32 | 0x8014;
                pChank0 = pChank0->next;
                pParts->pChank[wb] = pChank0;
                pBuf[4].I64[0] = ADR(pChank0->mTag[wb]) | 0x20000000;
            }
            pBuf[0].I64[0] = (int)((pParts->num * 4 - 4) % 20 + 4) | ((unsigned long)0x30000000 << 32 | 0x8000);
            pBuf[4].I64[0] = 0x60000000;
            if (pParts->next) {
                if (ready_flag & 2) {
                    pParts->pkt[wb][6].I64[0] = ADR(pParts->next->pkt[wb]) | 0x20000000;
                }
                pParts = pParts->next;
            }
        }
        ready_flag = 0;
    }
}

#endif
