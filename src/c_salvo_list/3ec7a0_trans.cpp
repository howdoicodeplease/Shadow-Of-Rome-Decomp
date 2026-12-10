// Recovered from c_salvo_list.cpp: trans at 0x3ec7a0, 5040 bytes.
// Fable clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classSALVO_LIST::trans at 0x3ec7a0 (c_salvo_list.cpp)

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class classSYSTEM;

class classSALVO_LIST {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;
    int mSelect_no;
    int mCursor_x;
    int mCursor_y;
    int mPage_no;
    int mNext_win_pos;
    unsigned char mNext_move_cnt;
    unsigned char mNew_icon_flg;
    unsigned char mMode;
    unsigned char mComplete_flg;
    void trans(void);
};

class SALVO_ACT_INFO_TBL {
public:
    float m0;
    signed char m4;
    unsigned char _pad_5[7];
};

class TILE {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned int Rgba;
    unsigned char _pad_c[3];
    unsigned char Fix;
    unsigned int Xy0;
    unsigned int Z0;
    unsigned int Xy1;
    unsigned int Z1;
};

struct SALNUM {
    unsigned short num : 15;
    unsigned short flg : 1;
};

class SAVEDATA_VIEW {
public:
    unsigned char _pad_0[1040];
    SALNUM mSalvo_num[256];
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;
    unsigned char _pad_5[10];
    unsigned char mMess_type;
    unsigned char _pad_10[1620 - 16];
    unsigned int mSalvo_flg[8];
    unsigned int mSalvo_new[8];
};

extern classCONFIGDATA Configdata;
extern unsigned int DAT_004bd2ec;
extern float DAT_004232f0[];
extern unsigned short DAT_00493b00[];
extern SALVO_ACT_INFO_TBL DAT_00483460[];
extern int DAT_004ea140 __attribute__((section(".data")));
extern int DAT_004f0800 __attribute__((section(".data")));
extern int DAT_004f0830 __attribute__((section(".data")));
extern int DAT_00551c00 __attribute__((section(".data")));
extern int DAT_00550148 __attribute__((section(".data")));

extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

#define System ((classSYSTEM *)&DAT_004ea140)
#define Prim_ot ((classPRIM_OT *)&DAT_004f0800)
#define Message ((classMESSAGE *)&DAT_004f0830)
#define Savedata ((SAVEDATA_VIEW *)&DAT_00551c00)
#define Anm_spr ((classANM_SPR *)&DAT_00550148)

#define FONT_COL(n) (Configdata.mLanguage != 1 ? ((((n) + 1) & 0xf) | 0x80) : (((n) & 0xf) | 0x70))
#define FLAG_CHK(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1f)))

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }

static inline int get_mode(void)
{
    int m;

    if (Configdata.mMess_type == 0) {
        m = Configdata.mLanguage;
        m = m == 2 ? 1 : m;
    } else {
        m = 2;
    }
    return m;
}

static inline unsigned int salvo_chk(unsigned char m, int no)
{
    unsigned short id;

    if (m == 0)
        return Savedata->mSalvo_num[(unsigned char)DAT_00493b00[no]].num;
    id = DAT_00493b00[no];
    return FLAG_CHK(Configdata.mSalvo_flg, (unsigned char)id);
}

static inline int salvo_new(unsigned char m, int no)
{
    if (m == 0)
        return Savedata->mSalvo_num[(unsigned char)DAT_00493b00[no]].flg;
    return FLAG_CHK(Configdata.mSalvo_new, (unsigned char)DAT_00493b00[no]);
}

void classSALVO_LIST::trans(void)
{
    SALVO_ACT_INFO_TBL * pSlv;
    TILE * pCursor;
    sceVu0IVECTOR size;
    unsigned int rgba;
    unsigned int rgba2;
    unsigned int chk;
    int flg;
    short px;
    short py;
    unsigned int trg;
    short x;
    short y;
    short no;
    unsigned char mode;
    short page;
    float f;

    trg = DAT_004bd2ec;
    rgba = (unsigned int)(64.0f * (1.0f + SinF(mCount << 7))) << 24 | 0x808080;
    rgba2 = (unsigned int)(64.0f * (1.0f + SinF(mCount << 6))) << 24 | 0x808080;
    mode = get_mode();

    if (mPage_no > 0) {
        spr_gp_disp(Anm_spr, (unsigned char)((trg & 0x400) ? 13 : 21), 8, -186, -32, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(Anm_spr, 24, 72, -186, -52, 0xfffff9, 3, 0x50808080, 256, 256, 0);
    }
    if (mPage_no < 5) {
        spr_gp_disp(Anm_spr, (unsigned char)((trg & 0x800) ? 14 : 20), 8, 186, -32, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp(Anm_spr, 25, 72, 186, -52, 0xfffff9, 3, 0x50808080, 256, 256, 0);
    }
    if (mSub_rno1 >= 2) {
        get_print_size(Message, size, 679, Configdata.mMess_type ? 3 : 0, 0xc88);
        x = 381 - size[2];
        mess_print(Message, 679, Configdata.mMess_type ? 3 : 0, x, 404, 0xc88, 0xfffff9, 80);
    }
    if (mNew_icon_flg) {
        py = mCursor_y * 34 - 114;
        px = mCursor_x * 36 - 126;
        spr_gp_disp(Anm_spr, 15, 8, px, py, 0xfffff6, 3, rgba, 256, 256, 0);
        spr_gp_disp(Anm_spr, 16, 8, px, py, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    }

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 8; x++) {
            no = x + y * 8 + mPage_no * 32;
            if (no >= 192)
                continue;
            px = x * 36 - 126;
            py = y * 34 - 114;
            chk = salvo_chk(mMode, no);
            if (chk) {
                if (x == mCursor_x && y == mCursor_y) {
                    if (mComplete_flg) {
                        spr_gp_disp(Anm_spr, 10, 72, px + 1, py, 0xfffff6, 3, 0x40808080, 256, 256, 0);
                        spr_gp_disp(Anm_spr, 9, 72, px + 1, py, 0xfffff6, 3, 0x80808080, 256, 256, 0);
                    } else {
                        spr_gp_disp(Anm_spr, 10, 72, px + 1, py, 0xfffff6, 3, 0x80808080, 256, 256, 0);
                    }
                } else {
                    flg = salvo_new(mMode, no);
                    if (!flg) {
                        spr_gp_disp(Anm_spr, 15, 8, px, py, 0xfffff6, 3, rgba, 256, 256, 0);
                        spr_gp_disp(Anm_spr, 16, 8, px, py, 0xfffff6, 3, 0x80808080, 256, 256, 0);
                    }
                    if (mComplete_flg)
                        spr_gp_disp(Anm_spr, 10, 72, px + 1, py, 0xfffff6, 3, rgba2, 256, 256, 0);
                    spr_gp_disp(Anm_spr, 9, 72, px + 1, py, 0xfffff6, 3, 0x80808080, 256, 256, 0);
                }
            } else {
                spr_gp_disp(Anm_spr, 18, 72, px, py + 1, 0xfffff6, 3, 0x80808080, 256, 256, 0);
                if (x == mCursor_x && y == mCursor_y) {
                    pCursor = (TILE *)packet_malloc(System, 32);
                    if (pCursor) {
                        pCursor->Tag = 0x80000000;
                        pCursor->Attribute = 0x14180046;
                        pCursor->Xy0 = (unsigned short)((px + 2036) << 4) | (py + 4117) << 19;
                        pCursor->Z0 = 0xfffff6;
                        pCursor->Xy1 = (unsigned short)((px + 2061) << 4) | (py + 4141) << 19;
                        pCursor->Z1 = 0xfffff6;
                        pCursor->Attribute |= 0x20800;
                        pCursor->Fix = 0;
                        pCursor->Rgba = 0x60000000;
                        entry(Prim_ot, pCursor, 3);
                    }
                }
            }
        }
    }

    if (mSub_rno1 < 2) {
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 8; x++) {
                no = x + y * 8 + (mSub_rno1 ? mPage_no - 1 : mPage_no + 1) * 32;
                if (no >= 192)
                    continue;
                px = y * 34 - 114;
                py = mNext_win_pos + (x * 36 - 126);
                    chk = salvo_chk(mMode, no);
                if (chk) {
                    flg = salvo_new(mMode, no);
                    if (!flg)
                        spr_gp_disp(Anm_spr, 16, 8, py, px, 0xfffff8, 3, 0x80808080, 256, 256, 0);
                    if (mComplete_flg)
                        spr_gp_disp(Anm_spr, 10, 72, py + 1, px, 0xfffff8, 3, rgba2, 256, 256, 0);
                    spr_gp_disp(Anm_spr, 9, 72, py + 1, px, 0xfffff8, 3, 0x80808080, 256, 256, 0);
                } else {
                    spr_gp_disp(Anm_spr, 18, 72, py, px + 1, 0xfffff8, 3, 0x80808080, 256, 256, 0);
                }
            }
        }
    }

    Num_print(mPage_no + 1, 336, 54, 0xccc, 0xfffff6, 80);
    Num_print(6, 368, 78, 0xccc, 0xfffff6, 80);
    Num_print(mSelect_no + 1, 102, 274, 0x130c88, 0xfffff6, 80);
    if (mMode == 0)
        chk = Savedata->mSalvo_num[(unsigned char)DAT_00493b00[mSelect_no]].num;
    else
        chk = FLAG_CHK(Configdata.mSalvo_flg, (unsigned char)DAT_00493b00[mSelect_no]);
    if (chk) {
        mess_print(Message, DAT_00493b00[mSelect_no], Configdata.mMess_type ? 9 : 8, 102, 305, FONT_COL(7) | 0xc00, 0xfffff6, 80);
        if (mMode == 0)
            Num_print(chk, 372, 274, 0x140c88, 0xfffff6, 80);
        pSlv = &DAT_00483460[DAT_00493b00[mSelect_no]];
        if (pSlv->m4 == 1) {
            if (mode == 1 || mode == 2)
                py = 309;
            else
                py = 306;
            mess_print(Message, 711, Configdata.mMess_type ? 3 : 0, 330, py, 0xc65, 0xfffff6, 80);
        }
        f = pSlv->m0;
        if (f >= 1000.0f)
            px = 355;
        else if (f >= 10.0f)
            px = 354;
        else
            px = 353;
        Num_print((unsigned int)f, px, 306, 0x240c88, 0xfffff6, 80);
        mess_print(Message, 335, Configdata.mMess_type ? 9 : 8, 361, 306, 0xc88, 0xfffff6, 80);
    }

    if (mSub_rno1 < 2) {
        page = mSub_rno1 ? mPage_no - 1 : mPage_no + 1;
        no = mCursor_x + mCursor_y * 8 + page * 32;
        Num_print(page + 1, (short)(mNext_win_pos + 336), 54, 0xccc, 0xfffff8, 80);
        Num_print(6, (short)(mNext_win_pos + 368), 78, 0xccc, 0xfffff8, 80);
        Num_print(no + 1, (short)(mNext_win_pos + 102), 274, 0x130c88, 0xfffff8, 80);
        if (mMode == 0)
            chk = Savedata->mSalvo_num[(unsigned char)DAT_00493b00[no]].num;
        else
            chk = FLAG_CHK(Configdata.mSalvo_flg, (unsigned char)DAT_00493b00[no]);
        if (chk) {
            mess_print(Message, DAT_00493b00[no], Configdata.mMess_type ? 9 : 8, (short)(mNext_win_pos + 102), 305, FONT_COL(7) | 0xc00, 0xfffff8, 80);
            if (mMode == 0)
                Num_print(chk, (short)(mNext_win_pos + 372), 274, 0x140c88, 0xfffff8, 80);
            pSlv = &DAT_00483460[DAT_00493b00[no]];
            if (pSlv->m4 == 1) {
                px = mNext_win_pos + 330;
                if (mode == 1 || mode == 2)
                    py = 309;
                else
                    py = 306;
                mess_print(Message, 711, Configdata.mMess_type ? 3 : 0, px, py, 0xc65, 0xfffff8, 80);
            }
            f = pSlv->m0;
            if (f >= 1000.0f)
                px = 355;
            else if (f >= 10.0f)
                px = 354;
            else
                px = 353;
            Num_print((unsigned int)f, (short)(mNext_win_pos + px), 306, 0x240c88, 0xfffff8, 80);
            mess_print(Message, 335, Configdata.mMess_type ? 9 : 8, (short)(mNext_win_pos + 361), 306, 0xc88, 0xfffff8, 80);
        }
    }
    if (mSub_rno1 < 2)
        spr_gp_disp(Anm_spr, 7, 8, mNext_win_pos, 0, 0xfffff7, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(Anm_spr, 7, 8, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
    spr_gp_disp(Anm_spr, 19, 8, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
