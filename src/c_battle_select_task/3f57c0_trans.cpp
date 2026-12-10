// Recovered from c_battle_select_task.cpp: trans at 0x3f57c0, 2188 bytes.
// group3 clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classBATTLE_SELECT_TASK::trans at 0x3f57c0, 2188 bytes (c_battle_select_task.cpp).

struct _BATTLE_SELECT_TBL {
    short Id;                      // +0x0
    unsigned short Type;           // +0x2
    unsigned short Msg;            // +0x4
    unsigned short Salvo_id;       // +0x6
    unsigned char _pad_8[8];
};

struct BATTLE_SEL {
    _BATTLE_SELECT_TBL *pBtbl;     // +0x0
    unsigned char _pad_4;
    signed char Rank;              // +0x5
    unsigned char _pad_6[2];
    int Score;                     // +0x8
};

struct RANK_SPR {
    signed char Spr;
    signed char Spr_big;
};

struct TYPE_INFO {
    unsigned short Msg;
    short Spr;
};

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};
class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};
class classAUDIENCE {
public:
    int salvo_area_check(unsigned short, unsigned char);
};
class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};
class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char _pad_2[6];
    classANM_SPR *mpSpr;           // +0x8
    signed char mTop;              // +0xc
    signed char mCursor;           // +0xd
    signed char mSel_num;          // +0xe
    signed char mf;                // +0xf
    signed char mSel_id;           // +0x10
    unsigned char mArrow;          // +0x11
    unsigned char _pad_12[4];
    short mX0;                     // +0x16
    short mX1;                     // +0x18
    short mX2;                     // +0x1a
    BATTLE_SEL mSel[1];            // +0x1c

    void trans(unsigned char flag);
};

extern classMESSAGE DAT_004f0830;
extern classAUDIENCE DAT_004fe920;
extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00494210[];
extern RANK_SPR DAT_00494220[];
extern TYPE_INFO DAT_00494230[];

short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

void classBATTLE_SELECT_TASK::trans(unsigned char flag)
{
    unsigned int ncol;
    int i;
    unsigned int col;
    unsigned short msg;
    int y;
    int sy;
    int size[4];
    unsigned int *p;
    int top;
    int idx;

    col = (DAT_00551404 != 1 ? 153 : 136) | 0xc00;
    for (i = 0, y = 150, sy = 158; i < 8; i++, y += 29, sy += 29) {
        if (mf + i < mSel_num) {
            msg = mSel[mf + i].pBtbl->Msg;
            DAT_004f0830.get_print_size(size, msg, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
            if (size[2] < 196) {
                DAT_004f0830.mess_print(msg, DAT_0055140f ? 3 : 0, 64, y, (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
            } else {
                DAT_004f0830.mess_print(msg, DAT_0055140f ? 3 : 0, 64, y, (DAT_00551404 != 1 ? 151 : 134) | 0xc00, 0xfffffc, 96);
            }
            if (DAT_00494220[mSel[mf + i].Rank].Spr >= 0)
                mpSpr->spr_gp_disp(DAT_00494220[mSel[mf + i].Rank].Spr, 68, 284, sy, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        }
    }
    if (mArrow & 1)
        mpSpr->spr_gp_disp(7, 68, 369, 117, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    if (mArrow & 2)
        mpSpr->spr_gp_disp(8, 68, 138, 117, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    if (mSel_id >= 0) {
        DAT_004f0830.mess_print(DAT_00494230[mSel[mCursor].pBtbl->Type].Msg, DAT_0055140f ? 9 : 8, 256, 118, col | 0x2000000, 0xfffffc, 96);
        ncol = col | 0x208000;
        Num_print(mSel[mCursor].Score, 443, 348, ncol, 0xfffffc, 96);
        mpSpr->spr_gp_disp(DAT_00494230[mSel[mCursor].pBtbl->Type].Spr, 68, 256, 256, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        if (flag == 0) {
            if (DAT_00494220[mSel[mCursor].Rank].Spr_big >= 0)
                mpSpr->spr_gp_disp(DAT_00494220[mSel[mCursor].Rank].Spr_big, 68, 397, 298, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        } else {
            mpSpr->spr_gp_disp(DAT_00494220[4].Spr, 68, 364, 276, 0xfffff9, 3, 0x80808080, 192, 192, 0);
            mpSpr->spr_gp_disp(DAT_00494220[3].Spr, 68, 364, 296, 0xfffff9, 3, 0x80808080, 192, 192, 0);
            mpSpr->spr_gp_disp(DAT_00494220[2].Spr, 68, 364, 316, 0xfffff9, 3, 0x80808080, 192, 192, 0);
            Num_print(DAT_004fe920.salvo_area_check(mSel[mCursor].pBtbl->Salvo_id, 4), 443, 266, ncol, 0xfffffc, 96);
            Num_print(DAT_004fe920.salvo_area_check(mSel[mCursor].pBtbl->Salvo_id, 3), 443, 286, ncol, 0xfffffc, 96);
            Num_print(DAT_004fe920.salvo_area_check(mSel[mCursor].pBtbl->Salvo_id, 2), 443, 306, ncol, 0xfffffc, 96);
        }
        p = (unsigned int *)DAT_004ea140.packet_malloc(32);
        p[0] = 0x80000000;
        p[1] = 0x14180246;
        p[1] = p[1] | 0x34000;
        *((unsigned char *)p + 15) = 56;
        p[2] = 0x2f404040;
        top = mTop * 29 + 146;
        p[4] = ((top + 3872) << 19) | 0x7350;
        p[5] = 0xfffff9;
        p[6] = ((top + 3898) << 19) | 0x8390;
        p[7] = 0xfffff9;
        DAT_004f0800.entry(p, 3);
    }
    DAT_004f0830.mess_print(682, DAT_0055140f ? 3 : 0, mX0, 388, col, 0xfffffc, 96);
    DAT_004f0830.mess_print(679, DAT_0055140f ? 3 : 0, mX1, 388, col, 0xfffffc, 96);
    DAT_004f0830.mess_print(686, DAT_0055140f ? 3 : 0, mX2, 388, col, 0xfffffc, 96);
    if (DAT_0055140f == 1) {
        mpSpr->spr_gp_disp(DAT_00494210[0], 68, 256, 256, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    } else {
        idx = DAT_0055140f == 0 ? (DAT_00551404 == 2 ? 1 : DAT_00551404) : 2;
        mpSpr->spr_gp_disp(DAT_00494210[(unsigned char)idx], 68, 256, 256, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    }
    mpSpr->spr_gp_disp(0, 4, 256, 256, 0xfffff9, 3, 0x80808080, 256, 256, 0);
}

#endif
