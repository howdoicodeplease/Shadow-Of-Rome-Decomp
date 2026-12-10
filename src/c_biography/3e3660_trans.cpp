// Recovered from c_biography.cpp: trans at 0x3e3660, 2960 bytes.
// big10 clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classBIOGRAPHY::trans  0x3e3660  (2960 bytes)
// Draws the biography screen: the open entry (portrait, name, page counter
// and arrows) when one is open, the scrolling list of people with their
// "new" marks, the button guide and the list cursor bar.

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class classSYSTEM;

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

struct BIOGRP_PERSON_DATA {
    short m0;                       // +0x0 name message
    unsigned char num;              // +0x2
    unsigned char m3;               // +0x3 portrait sprite
    unsigned short *pDay;           // +0x4
};

class classBIOGRAPHY {
public:
    unsigned char _pad_0[0xfad];
    unsigned char mFade_rno;        // +0xfad
    unsigned char mFade_mode;       // +0xfae
    unsigned char _pad_faf;
    int mfb0;                       // +0xfb0
    unsigned char _pad_fb4[4];
    unsigned char mfb8;             // +0xfb8
    unsigned char _pad_fb9;
    unsigned char mfba;             // +0xfba
    unsigned char mfbb;             // +0xfbb
    int mfbc;                       // +0xfbc
    int mfc0;                       // +0xfc0
    unsigned char _pad_fc4[2];
    unsigned char mNum;             // +0xfc6
    unsigned char mfc7;             // +0xfc7
    signed char mCursor;            // +0xfc8
    signed char mfc9;               // +0xfc9
    signed char mDisp;              // +0xfca
    unsigned char _pad_fcb;
    unsigned char mCount[15];       // +0xfcc
    void trans(void);
};

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

extern float DAT_004232f0[];
extern unsigned int DAT_004bd2ec;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_005528b4;
extern BIOGRP_PERSON_DATA DAT_00488720[];
extern char DAT_004f0830[];
extern char DAT_004ea140[];
extern char DAT_004f0800[];

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned char, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

#define Message ((classMESSAGE *)DAT_004f0830)
#define SPR ((classANM_SPR *)this)
#define MESS_FLAG (DAT_0055140f ? 3 : 0)
#define MESS_LIST (DAT_0055140f ? 9 : 8)
#define COL(a, b) (DAT_00551404 != 1 ? b : a)

void classBIOGRAPHY::trans(void)
{
    TILE *pCursor;
    BIOGRP_PERSON_DATA *pTbl;
    sceVu0IVECTOR size;
    unsigned int rgba;
    int flg;
    short i;
    short n;
    short x;
    short y;
    unsigned int trg;
    unsigned int rep;
    unsigned int on;

    trg = DAT_004bd318;
    rep = DAT_004bd310;
    on = DAT_004bd2ec;
    rgba = ((unsigned int)(64.0f * (1.0f + DAT_004232f0[(short)(mfb0 << 7) & 0xfff])) << 24) | 0x808080;
    if (!mfb8) {
        return;
    }
    if (mNum == 0) {
        get_print_size(Message, size, 679, MESS_FLAG, 0xc88);
        x = 327 - size[2];
        mess_print(Message, 679, MESS_FLAG, x, 368, 0xc88, 0xfffff6, 80);
        spr_gp_disp(SPR, 1, 8, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(SPR, 0, 8, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
        return;
    }
    if (mFade_rno == 1) {
        pTbl = &DAT_00488720[mCursor];
        spr_gp_disp(SPR, (on & 0x400) ? 12 : 10, 8, -168, -32, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(SPR, (on & 0x800) ? 13 : 11, 8, 168, -32, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(SPR, 29, 72, -166, -52, 0xfffff9, 3, 0x50808080, 256, 256, 0);
        spr_gp_disp(SPR, 30, 72, 166, -52, 0xfffff9, 3, 0x50808080, 256, 256, 0);
        if (mCount[mCursor] > 1 && mFade_mode > 2) {
            spr_gp_disp(SPR, (trg & 0x10) ? 5 : 3, 8, 0, 136, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        }
        if (mFade_mode >= 3) {
            flg = COL(136, 153) | 0x2000c00;
            mess_print(Message, pTbl->m0, MESS_LIST, 256, 250, flg, 0xfffff9, mfbb);
            get_print_size(Message, size, 679, MESS_FLAG, 0xc88);
            x = 383 - size[2];
        mess_print(Message, 679, MESS_FLAG, x, 384, 0xc88, 0xfffff9, 80);
        }
        mess_print(Message, pTbl->m0 + mfc7, MESS_LIST, 104, 268, COL(119, 136) | 0x2c00, 0xfffff9, mfba);
        if (mCount[mCursor] > 1) {
            mess_print(Message, 654, MESS_FLAG, 395, 248, 0x2c88, 0xfffff9, mfbb);
            Num_print(mfc7, 384, 248, 0x12c88, 0xfffff9, mfbb);
            Num_print(mCount[mCursor], 400, 248, 0x12c88, 0xfffff9, mfbb);
        }
        spr_gp_disp(SPR, pTbl->m3, 8, mfbc, -100, 0xfffff8, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(SPR, 9, 8, mfbc, 0, 0xfffff8, 3, 0x80808080, 256, 256, 0);
        if (mFade_mode < 2) {
            pTbl = &DAT_00488720[mfc9];
            spr_gp_disp(SPR, pTbl->m3, 8, mfc0, -100, 0xfffff7, 3, 0x80808080, 256, 256, 0);
            spr_gp_disp(SPR, 9, 8, mfc0, 0, 0xfffff7, 3, 0x80808080, 256, 256, 0);
        }
    }
    if (mFade_rno == 0) {
        if (mCursor > 0) {
            spr_gp_disp(SPR, (rep & 0x20) ? 4 : 2, 8, 0, -110, 0xfffff7, 3, 0x80808080, 256, 256, 0);
        }
        if (mCursor < mNum - 1) {
            spr_gp_disp(SPR, (rep & 0x10) ? 5 : 3, 8, 0, 109, 0xfffff7, 3, 0x80808080, 256, 256, 0);
        }
    }
    n = mNum < 8 ? mNum : 8;
    for (i = 0; i < n; i++) {
        if (!(DAT_005528b4 & (1 << (i + (mCursor - mDisp))))) {
            if (!DAT_0055140f) {
                flg = DAT_00551404;
                flg = (flg == 2) ? 1 : flg;
            } else {
                flg = 2;
            }
            x = ((unsigned char)flg == 1) ? -93 : -86;
            y = i * 24 - 85;
            spr_gp_disp(SPR, 6, 8, x, y, 0xfffff7, 3, rgba, 256, 256, 0);
            spr_gp_disp(SPR, 7, 8, x, y, 0xfffff7, 3, 0x80808080, 256, 256, 0);
        }
    }
    for (i = 0; i < n; i++) {
        y = i * 24 + 172;
        pTbl = &DAT_00488720[i + (mCursor - mDisp)];
        flg = COL(119, 136) | 0x2000c00;
        mess_print(Message, pTbl->m0, MESS_LIST, 256, y, flg, 0xfffff6, 80);
    }
    get_print_size(Message, size, 679, MESS_FLAG, 0xc88);
    x = 327 - size[2];
    mess_print(Message, 679, MESS_FLAG, x, 376, 0xc88, 0xfffff6, 80);
    get_print_size(Message, size, 682, MESS_FLAG, 0xc88);
    x -= (short)(size[2] + 35);
    mess_print(Message, 682, MESS_FLAG, x, 376, 0xc88, 0xfffff6, 80);
    pCursor = (TILE *)packet_malloc((classSYSTEM *)DAT_004ea140, 32);
    if (pCursor) {
        y = mDisp * 24 + 160;
        pCursor->Tag = 0x80000000;
        pCursor->Attribute = 0x14180246;
        *(unsigned int *)&pCursor->X0 = ((y + 3872) << 19) | 0x7960;
        pCursor->Z0 = 0xfffff5;
        *(unsigned int *)&pCursor->X1 = ((y + 3896) << 19) | 0x86a0;
        pCursor->Z1 = 0xfffff5;
        pCursor->Attribute |= 0x34000;
        pCursor->Fix = 56;
        *(unsigned int *)&pCursor->R0 = 0x2f404040;
        entry((classPRIM_OT *)DAT_004f0800, pCursor, 3);
    }
    spr_gp_disp(SPR, 1, 8, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(SPR, 0, 72, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
