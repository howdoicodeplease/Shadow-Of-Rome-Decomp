// Recovered from c_saveload.cpp: disp_slot_cursor at 0x33c410, 232 bytes.
// disp_slot_cursor matched (group2)

#ifndef RECOVERED_DISP_SLOT_CURSOR_CPP
#define RECOVERED_DISP_SLOT_CURSOR_CPP

// classSAVELOAD::disp_slot_cursor at 0x33c410 (c_saveload.cpp).

class classPRIM_OT;
class classSYSTEM;

class classSAVELOAD {
public:
    unsigned char _pad_0[7];
    signed char m7;    // +0x7

    void disp_slot_cursor(void);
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

extern int DAT_004ea140 __attribute__((section(".data")));
extern int DAT_004f0800 __attribute__((section(".data")));

extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

void classSAVELOAD::disp_slot_cursor(void)
{
    TILE * pTile;
    unsigned int base_y;
    int i;

    pTile = (TILE *)packet_malloc((classSYSTEM *)&DAT_004ea140, 64);
    i = 0;
    do {
        if (i == m7) {
            pTile->m0 = 0x80000000;
            pTile->m4 = 0x14180046;
            base_y = i ? 54 : 30;
            pTile->m10 = ((base_y + 0xf20) << 19) | 0x7be0;
            pTile->m14 = 0x00fffffb;
            pTile->m18 = ((base_y + 0xf38) << 19) | 0x8e20;
            pTile->m1c = 0x00fffffb;
            pTile->m4 |= 0x20800;
            pTile->mf = 0;
            pTile->m8 = 0x40001020;
            entry((classPRIM_OT *)&DAT_004f0800, pTile, 3);
        }
        i++;
        pTile = (TILE *)((char *)pTile + 0x20);
    } while (i < 2);
}

#endif
