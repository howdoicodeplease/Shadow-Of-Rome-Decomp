// Recovered from c_omake_task.cpp: trans_art at 0x3fa0b0, 2020 bytes.
// fable2 clean C

// Recovered from c_omake_task.cpp: trans_art at 0x3fa0b0, 2020 bytes.
// classOMAKE_TASK::trans_art: draws a thumbnail page of the art gallery: the
// pulsing arrows, the four bars of the cursor frame, the six thumbnails of
// the page, the picture counter, the title of the picture and the guide.

#ifndef RECOVERED_TRANS_ART_CPP
#define RECOVERED_TRANS_ART_CPP

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class classSYSTEM;

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;        // +0x04
    unsigned char _pad_5[10];
    unsigned char mMess_type;       // +0x0f
};

class TILE {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned char R0;
    unsigned char G0;
    unsigned char B0;
    unsigned char A0;
    unsigned char Fog_r;
    unsigned char Fog_g;
    unsigned char Fog_b;
    unsigned char Fix;
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short X1;
    unsigned short Y1;
    unsigned int Z1;
};

class classOMAKE_TASK {
public:
    unsigned char _pad_0[0xfb8];
    classANM_SPR *mpSpr;            // +0xfb8
    unsigned char _pad_fbc[4];
    unsigned char mCol;             // +0xfc0
    unsigned char mRow;             // +0xfc1
    unsigned char mPage;            // +0xfc2
    unsigned char mPage_next;       // +0xfc3
    unsigned char mPic_no;          // +0xfc4
    unsigned char mPic_next;        // +0xfc5
    unsigned char mCount;           // +0xfc6
    void trans_art(void);
};

extern classCONFIGDATA Configdata;
extern float DAT_004232f0[];
extern unsigned char DAT_00494c10[8][6];
extern char System[];
extern char Prim_ot[];
extern char Message[];

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)
// Screen position packed for the GS: 12.4 fixed x in the low half, y above.
#define GS_XY(x, y) ((((x) << 4) & 0xffff) | ((y) << 19))

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }

static inline void tile_set(TILE *pTile, unsigned int xy0, unsigned int xy1)
{
    pTile->Tag = 0x80000000;
    pTile->Attribute = 0x14180206;
    *(unsigned int *)&pTile->X0 = xy0;
    pTile->Z0 = 0xfffff7;
    *(unsigned int *)&pTile->X1 = xy1;
    pTile->Z1 = 0xfffff7;
    *(unsigned int *)&pTile->R0 = 0x8000cccc;
}

void classOMAKE_TASK::trans_art(void)
{
    sceVu0IVECTOR size;
    unsigned int rgba;
    TILE *pTile;
    short x;
    short y;
    unsigned int col;

    rgba = (unsigned int)(64.0f * (1.0f + SinF(mCount << 7))) << 24 | 0x808080;
    pTile = (TILE *)packet_malloc((classSYSTEM *)System, 128);
    if (pTile) {
        x = mCol * 117 + 144;
        y = mRow * 91 + 151;
        tile_set(pTile, GS_XY(x + 1738, y + 3828), GS_XY(x + 1847, y + 3833));
        entry((classPRIM_OT *)Prim_ot, pTile, 3);
        pTile++;
        tile_set(pTile, GS_XY(x + 1738, y + 3833), GS_XY(x + 1743, y + 3912));
        entry((classPRIM_OT *)Prim_ot, pTile, 3);
        pTile++;
        tile_set(pTile, GS_XY(x + 1842, y + 3833), GS_XY(x + 1847, y + 3912));
        entry((classPRIM_OT *)Prim_ot, pTile, 3);
        pTile++;
        tile_set(pTile, GS_XY(x + 1738, y + 3912), GS_XY(x + 1847, y + 3917));
        entry((classPRIM_OT *)Prim_ot, pTile, 3);
    }
    spr_gp_disp(mpSpr, 1, 12, 256, 256, 0xfffff6, 3, rgba, 256, 256, 0);
    spr_gp_disp(mpSpr, 2, 12, 256, 256, 0xfffff6, 3, rgba, 256, 256, 0);
    spr_gp_disp(mpSpr, 51, 76, 256, 256, 0xfffff6, 3, 0x70808080, 256, 256, 0);
    spr_gp_disp(mpSpr, 52, 76, 256, 256, 0xfffff6, 3, 0x70808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][0], 76, 144, 151, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][1], 76, 261, 151, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][2], 76, 378, 151, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][3], 76, 144, 242, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][4], 76, 261, 242, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpSpr, DAT_00494c10[mPage][5], 76, 378, 242, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    mess_print((classMESSAGE *)Message, 654, MESS_FLAG, 400, 64, 0xc88, 0xfffff9, 80);
    Num_print(mPic_no + 1, 398, 64, 0x220c88, 0xfffff6, 80);
    Num_print(48, 426, 64, 0x220c88, 0xfffff6, 80);
    col = COL(136, 153) | 0x2000c00;
    mess_print((classMESSAGE *)Message, mPic_no + 576, Configdata.mMess_type ? 9 : 8, 256, 353, col, 0xfffff6, 80);
    get_print_size((classMESSAGE *)Message, size, 679, MESS_FLAG, 0xc88);
    x = 399 - size[2];
    mess_print((classMESSAGE *)Message, 679, MESS_FLAG, x, 398, 0xc88, 0xfffff6, 80);
    get_print_size((classMESSAGE *)Message, size, 682, MESS_FLAG, 0xc88);
    x -= (short)(size[2] + 35);
    mess_print((classMESSAGE *)Message, 682, MESS_FLAG, x, 398, 0xc88, 0xfffff6, 80);
    spr_gp_disp(mpSpr, 0, 76, 256, 256, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
