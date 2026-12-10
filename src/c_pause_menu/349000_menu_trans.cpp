// Recovered from c_pause_menu.cpp: menu_trans at 0x349000, 616 bytes.
// DeepSeek rewrite: retail DWARF locals only; rgba = (unsigned int)(pos_y | 0x2000000) | 0xc00 keeps the or/ori split

#ifndef RECOVERED_MENU_TRANS_CPP
#define RECOVERED_MENU_TRANS_CPP

#ifndef RECOVERED_PAUSE_MENU_TRANS_CPP
#define RECOVERED_PAUSE_MENU_TRANS_CPP

// classPAUSE_MENU::menu_trans at 0x349000 (616 bytes, c_pause_menu.cpp).

class classANM_SPR;

class classMESSAGE {
public:
    short mess_print(unsigned short mess_no, unsigned char list_no, short pos_x, short pos_y,
                     unsigned int style, unsigned int z, unsigned char scale);
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classPRIM_OT {
public:
    void entry(void *pPacket, unsigned int pri);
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

struct PAUSE_ITEM {
    signed char mNo;
    signed char m1;
    unsigned short mMess_no;
};

class classPAUSE_MENU {
public:
    char pad0[4];
    unsigned char m4;
    unsigned char m5;
    unsigned char m6;
    signed char m7;
    char pad8[0x10 - 8];
    PAUSE_ITEM *m10;
    void menu_trans();
};

extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern char DAT_00550148[];
extern classMESSAGE DAT_004f0830;
extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void classPAUSE_MENU::menu_trans()
{
    int i;
    int pos_y;
    int pos_d;
    int scale;
    unsigned int style_flag_off;
    unsigned int rgba;
    unsigned int y;
    TILE *pTile;

    pos_y = (DAT_00551404 != 1 ? 0x99 : 0x88);
    pos_d = m7 * m7;
    style_flag_off = ((128 - m7 * 16) << 24) | 0x808080;
    scale = pos_d + 256;
    spr_gp_disp((classANM_SPR *)DAT_00550148, 0, 76, 256, 256 - pos_d, 0xfffff9, 2, style_flag_off, scale, scale, 0);
    style_flag_off = (style_flag_off >> 1) & 0xff000000;
    rgba = style_flag_off | 0x101010;
    y = pos_d * 4 + 264;
    spr_gp_disp((classANM_SPR *)DAT_00550148, 0, 76, y, y, 0xfffff9, 2, rgba, scale, scale, 0);
    rgba = (unsigned int)(pos_y | 0x2000000) | 0xc00;
    pos_y = 230 - pos_d - m6 * 15;
    for (i = 0; i < m6; i++, pos_y += 30) {
        DAT_004f0830.mess_print(m10[i].mMess_no, DAT_0055140f ? 3 : 0, 256, pos_y, rgba, 0xfffffc, 80);
    }
    pTile = (TILE *)DAT_004ea140.packet_malloc(32);
    pTile->Tag = 0x80000000;
    pTile->Attribute = 0x14180246;
    pTile->Attribute |= 0x34000;
    pTile->Fix = 56;
    *(unsigned int *)&pTile->R0 = 0x2f404040;
    y = 216 - pos_d - m6 * 15 + m5 * 30;
    *(unsigned int *)&pTile->X0 = (((176 + 0x700) << 4) & 0xffff) | ((y + 0xf20) << 19);
    pTile->Z0 = 0xfffff9;
    *(unsigned int *)&pTile->X1 = (((340 + 0x700) << 4) & 0xffff) | ((y + 28 + 0xf20) << 19);
    pTile->Z1 = 0xfffff9;
    DAT_004f0800.entry(pTile, 3);
}

#endif

#endif
