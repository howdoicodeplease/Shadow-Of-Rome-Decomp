// Recovered from c_effect_common.cpp: entry at 0x1eb240, 1584 bytes.

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// entry at 0x1eb240, 1584 bytes.

#ifndef RECOVERED_EFC_SYS_COMMON_ENTRY_CPP
#define RECOVERED_EFC_SYS_COMMON_ENTRY_CPP

#include "include/vu0.h"

class classEFC_WORK;

class classEFFECT {
public:
    void entry00(void);
    void entry01(void);
    void entry02(void);
    void entry03(void);
    void entry04(void);
    void entry05(void);
    void entry06(void);
    void entry07(void);
    void entry08(void);
    void entry09(void);
    void entry0a(void);
    void entry0b(void);
    void entry0c(void);
    void entry0d(void);
    void entry0e(void);
    void entry0f(void);
    void entry10(void);
    void entry11(void);
    void entry12(void);
    void entry13(void);
    void entry14(void);
    void entry15(void);
    void entry16(void);
    void entry17(void);
};

class classEFC_WORK {
public:
    unsigned char _pad_0[0xc];
    classEFC_WORK *mpNext;          // +0xc
    unsigned char _pad_10[0x24];
    void (*mpEntry)(classEFC_WORK *); // +0x34
    unsigned char _pad_38[0x16];
    unsigned char mEntry_no;        // +0x4e
    unsigned char mStop;            // +0x4f
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[0x1c];
    float mScale;                   // +0x1c
    unsigned char _pad_20[0x40];
    classEFC_WORK *mpTop;           // +0x60

    void entry(void);
};

typedef void (classEFFECT::*ENTRY_FUNC)(void);

extern ENTRY_FUNC DAT_004fe800[24];
extern signed char DAT_004b1c28 __attribute__((section(".sdata")));
extern unsigned int DAT_004ecd3c;
extern unsigned int DAT_004ecd40;
extern sceVu0FMATRIX DAT_004d39b0;
extern sceVu0FMATRIX DAT_004d3a70;
extern sceVu0FVECTOR DAT_004c8b40;

void classEFC_SYS_COMMON::entry(void)
{
    classEFC_WORK * pEw;
    unsigned int packet_limit;

    if (!DAT_004b1c28) {
        DAT_004fe800[0] = &classEFFECT::entry00;
        DAT_004fe800[1] = &classEFFECT::entry01;
        DAT_004fe800[2] = &classEFFECT::entry02;
        DAT_004fe800[3] = &classEFFECT::entry03;
        DAT_004fe800[4] = &classEFFECT::entry04;
        DAT_004fe800[5] = &classEFFECT::entry05;
        DAT_004fe800[6] = &classEFFECT::entry06;
        DAT_004fe800[7] = &classEFFECT::entry07;
        DAT_004fe800[8] = &classEFFECT::entry08;
        DAT_004fe800[9] = &classEFFECT::entry09;
        DAT_004fe800[10] = &classEFFECT::entry0a;
        DAT_004fe800[11] = &classEFFECT::entry0b;
        DAT_004fe800[12] = &classEFFECT::entry0c;
        DAT_004fe800[13] = &classEFFECT::entry0d;
        DAT_004fe800[14] = &classEFFECT::entry0e;
        DAT_004fe800[15] = &classEFFECT::entry0f;
        DAT_004fe800[16] = &classEFFECT::entry10;
        DAT_004fe800[17] = &classEFFECT::entry11;
        DAT_004fe800[18] = &classEFFECT::entry12;
        DAT_004fe800[19] = &classEFFECT::entry13;
        DAT_004fe800[20] = &classEFFECT::entry14;
        DAT_004fe800[21] = &classEFFECT::entry15;
        DAT_004fe800[22] = &classEFFECT::entry16;
        DAT_004fe800[23] = &classEFFECT::entry17;
        DAT_004b1c28 = 1;
    }
    packet_limit = DAT_004ecd40 - 0x8000;
    pEw = mpTop;
    sceVu0CopyMatrix((float (*)[4])0x70000300, DAT_004d39b0);
    sceVu0CopyMatrix((float (*)[4])0x70000340, DAT_004d3a70);
    sceVu0CopyVector((float *)0x70000380, DAT_004c8b40);
    *(float *)0x70000390 = mScale * mScale;
    while (pEw) {
        if (!pEw->mStop) {
            if (pEw->mpEntry) {
                pEw->mpEntry(pEw);
            } else {
                (((classEFFECT *)pEw)->*DAT_004fe800[pEw->mEntry_no])();
            }
            if (packet_limit < DAT_004ecd3c) {
                break;
            }
        }
        pEw = pEw->mpNext;
    }
}

#endif

#endif
