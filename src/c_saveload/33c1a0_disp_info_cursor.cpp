// Recovered from c_saveload.cpp: disp_info_cursor at 0x33c1a0, 272 bytes.

// disp_info_cursor at 0x33c1a0, 272 bytes.

#ifndef RECOVERED_DISP_INFO_CURSOR_CPP
#define RECOVERED_DISP_INFO_CURSOR_CPP

#include "include/vu0.h"

class classPRIM_OT;
class classSYSTEM;

class classSAVELOAD {
public:
    unsigned char _pad_0[8];
    char m8;   // +0x8
    unsigned char _pad_9[0x5d - 9];
    char m5d;  // +0x5d

    void disp_info_cursor(void);
};

struct TILE {
    unsigned int m0;   // +0x00
    unsigned int m4;   // +0x04
    unsigned int m8;   // +0x08
    unsigned char _pad_c[3];
    unsigned char mf;  // +0x0f
    unsigned int m10;  // +0x10
    unsigned int m14;  // +0x14
    unsigned int m18;  // +0x18
    unsigned int m1c;  // +0x1c
};

extern int DAT_0046f990 __attribute__((section(".data")));
extern int DAT_004ea140 __attribute__((section(".data")));
extern int DAT_004f0800 __attribute__((section(".data")));

extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

void classSAVELOAD::disp_info_cursor(void)
{
    unsigned int pos_tbl[4] = {0x68, 0x92, 0xbb, 0xe4};
    TILE * pTile = (TILE *)packet_malloc((classSYSTEM *)&DAT_004ea140, 128);
    int i = 0;

    do {
        if (i == (int)m8 - (int)m5d) {
            pTile->m0 = 0x80000000;
            pTile->m4 = 0x14180046;

            unsigned int base_y = pos_tbl[i];
            pTile->m10 = ((base_y + 0xf20) << 19) | 0x7280;
            pTile->m14 = 0x00fffffb;
            pTile->m18 = ((base_y + 0xf49) << 19) | 0x8de0;
            pTile->m1c = 0x00fffffb;
            pTile->m4 |= 0x20800;
            pTile->mf = 0;
            pTile->m8 = 0x40001020;
            entry((classPRIM_OT *)&DAT_004f0800, pTile, 3);
        }
        i++;
        pTile = (TILE *)((char *)pTile + 0x20);
    } while (i < 4);
}

#endif
