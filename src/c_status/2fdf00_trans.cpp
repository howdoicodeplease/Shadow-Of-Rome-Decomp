// Recovered from c_status.cpp: trans at 0x2fdf00, 5216 bytes.
// fable clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classSTATUS::trans at 0x2fdf00 (c_status.cpp)

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class classSAVEDATA;
class classSYSTEM;

class STA_DISP_TBL {
public:
    short mess_id;
    short mess_no;
    short no;
    unsigned short attr;
};

class classSTATUS {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;
    signed char mCursor_no;
    signed char mDetail_no;
    signed char mDetail_num;
    unsigned char mDetail_cnt;
    int mDetail_pos_x;
    int mDetail_pos_y;
    signed char mDisp_num[9];
    unsigned char mNormal_no[9];
    unsigned char mDetail_flg[9];
    unsigned char mNormal_num;
    void trans(void);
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

struct CAREER_BIT {
    unsigned int num : 31;
    unsigned int flg : 1;
};

class SAVEDATA_VIEW {
public:
    unsigned char _pad_0[0x1134];
    CAREER_BIT Career[138];
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;
    unsigned char _pad_5[10];
    unsigned char mMess_type;
};

extern classCONFIGDATA Configdata;
extern unsigned int DAT_004bd310;
extern float DAT_004232f0[];
extern unsigned int DAT_004be314;
extern unsigned int DAT_00552664;
extern int DAT_004ea140 __attribute__((section(".data")));
extern int DAT_004f0800 __attribute__((section(".data")));
extern int DAT_004f0830 __attribute__((section(".data")));
extern int DAT_00551c00 __attribute__((section(".data")));
extern int DAT_00550148 __attribute__((section(".data")));
extern STA_DISP_TBL DAT_00469290[];
extern STA_DISP_TBL *DAT_004696f0[];

extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int get_career(classSAVEDATA *, int);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

#define System ((classSYSTEM *)&DAT_004ea140)
#define Prim_ot ((classPRIM_OT *)&DAT_004f0800)
#define Message ((classMESSAGE *)&DAT_004f0830)
#define Savedata ((classSAVEDATA *)&DAT_00551c00)
#define Anm_spr ((classANM_SPR *)&DAT_00550148)

#define FONT_COL(n) (Configdata.mLanguage != 1 ? ((((n) + 1) & 0xf) | 0x80) : (((n) & 0xf) | 0x70))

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

void classSTATUS::trans(void)
{
    STA_DISP_TBL * pDisp;
    TILE * pCursor;
    sceVu0IVECTOR size;
    unsigned int rgba;
    int flg;
    unsigned int num;
    short i;
    short n;
    short x;
    short y;
    short mess_id;
    unsigned int ho;
    unsigned int mi;
    unsigned int se;
    unsigned char new_flg;
    unsigned int trg;
    unsigned char mode;
    unsigned int attr;

    trg = DAT_004bd310;
    rgba = (unsigned int)(64.0f * (1.0f + SinF(mCount << 7))) << 24 | 0x808080;
    mode = get_mode();

    if (mSub_rno1 == 0) {
      pCursor = (TILE *)packet_malloc(System, 64);
      if (pCursor) {
        y = mCursor_no * 28 + 110;
        pCursor->Tag = 0x80000000;
        pCursor->Attribute = 0x14180246;
        pCursor->Xy0 = (y + 3872) << 19 | 0x7540;
        pCursor->Z0 = 0xfffff6;
        pCursor->Xy1 = (y + 3898) << 19 | 0x8a80;
        pCursor->Z1 = 0xfffff6;
        pCursor->Attribute |= 0x34000;
        pCursor->Fix = 0x38;
        pCursor->Rgba = 0x2f404040;
        entry(Prim_ot, pCursor, 3);
        pCursor[1].Tag = 0x80000000;
        pCursor[1].Attribute = 0x14180246;
        pCursor[1].Xy0 = 0x7aa07ce0;
        pCursor[1].Z0 = 0xfffff6;
        pCursor[1].Xy1 = 0x7b708c20;
        pCursor[1].Z1 = 0xfffff6;
        pCursor[1].Attribute |= 0x32000;
        pCursor[1].Fix = 0x18;
        pCursor[1].Rgba = 0x2f000000;
        entry(Prim_ot, &pCursor[1], 3);
      }
    }

    for (i = 0; i < mNormal_num; i++) {
        y = i * 28 + 114;
        pDisp = &DAT_00469290[mNormal_no[i]];
        switch (pDisp->mess_id) {
        case 0:
            mess_id = Configdata.mMess_type ? 3 : 0;
            break;
        case 1:
        default:
            mess_id = Configdata.mMess_type ? 9 : 8;
            break;
        }
        attr = FONT_COL(7) | 0xc00;
        mess_print(Message, pDisp->mess_no, mess_id, 92, y, attr, 0xfffff6, 80);
        get_print_size(Message, size, pDisp->mess_no, mess_id, attr);
        if (!((SAVEDATA_VIEW *)&DAT_00551c00)->Career[pDisp->no].flg) {
            x = size[2] - 146;
            spr_gp_disp(Anm_spr, 15, 8, x, (short)(y - 246), 0xfffff6, 3, rgba, 256, 256, 0);
            spr_gp_disp(Anm_spr, 16, 8, x, (short)(y - 246), 0xfffff6, 3, 0x80808080, 256, 256, 0);
        }
    }

    num = DAT_004be314 + get_career(Savedata, 1);
    if (mode != 6 && mode != 7)
        attr = FONT_COL(6) | 0xc00;
    else
        attr = FONT_COL(5) | 0xc00;
    mess_print(Message, 512, Configdata.mMess_type ? 9 : 8, 214, 56, attr, 0xfffff6, 80);
    ho = num / 216000;
    if (ho > 999) {
        se = 59;
        ho = 999;
        mi = 59;
    } else {
        mi = num / 3600 % 60;
        se = num / 60 % 60;
    }
    mess_print(Message, 653, Configdata.mMess_type ? 3 : 0, 421, 54, 0xc88, 0xfffff6, 80);
    if (ho != 0) {
        mess_print(Message, 653, Configdata.mMess_type ? 3 : 0, 397, 54, 0xc88, 0xfffff6, 80);
        Num_print(ho, 398, 56, 0x200c88, 0xfffff6, 80);
    }
    Num_print(mi, 402, 56, 0x120c88, 0xfffff6, 80);
    Num_print(se, 426, 56, 0x120c88, 0xfffff6, 80);

    pDisp = &DAT_00469290[mNormal_no[mCursor_no]];
    if (mSub_rno1 == 0) {
        get_print_size(Message, size, 679, Configdata.mMess_type ? 3 : 0, 0xc88);
        x = 399 - size[2];
        mess_print(Message, 679, Configdata.mMess_type ? 3 : 0, x, 384, 0xc88, 0xfffff6, 80);
        get_print_size(Message, size, 684, Configdata.mMess_type ? 3 : 0, 0xc88);
        x -= (short)(size[2] + 37);
        mess_print(Message, 684, Configdata.mMess_type ? 3 : 0, x, 384, 0xc88, 0xfffff6, 80);
    } else if (mSub_rno1 == 1) {
        if (mDetail_no > 0)
            spr_gp_disp(Anm_spr, (unsigned char)((trg & 0x20) ? 11 : 22), 8, mDetail_pos_x, mDetail_pos_y - 108, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        if (mDetail_no < mDetail_num - 6)
            spr_gp_disp(Anm_spr, (unsigned char)((trg & 0x10) ? 12 : 23), 8, mDetail_pos_x, mDetail_pos_y + 91, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        get_print_size(Message, size, 679, Configdata.mMess_type ? 3 : 0, 0xc88);
        x = 399 - size[2];
        mess_print(Message, 679, Configdata.mMess_type ? 3 : 0, x, 384, 0xc88, 0xfffff6, 80);

        pCursor = (TILE *)packet_malloc(System, 64);
        if (pCursor) {
            x = mDetail_pos_x + 84;
            for (i = 0; i < 2; i++) {
                y = mDetail_pos_y + 158 + i * 176;
                pCursor->Tag = 0x80000000;
                pCursor->Attribute = 0x14180246;
                pCursor->Xy0 = (unsigned short)((x + 1792) << 4) | (y + 3872) << 19;
                pCursor->Z0 = 0xfffff8;
                pCursor->Xy1 = (unsigned short)((x + 2132) << 4) | (y + 3876) << 19;
                pCursor->Z1 = 0xfffff8;
                pCursor->Attribute |= 0x22000;
                pCursor->Fix = 0;
                pCursor->Rgba = 0x60001020;
                entry(Prim_ot, pCursor, 3);
                pCursor++;
            }
        }

        x = mDetail_pos_x + 92;
        y = mDetail_pos_y + 114;
        switch (pDisp->mess_id) {
        case 0:
            mess_id = Configdata.mMess_type ? 3 : 0;
            break;
        case 1:
        default:
            mess_id = Configdata.mMess_type ? 9 : 8;
            break;
        }
        mess_print(Message, pDisp->mess_no, mess_id, x, y, FONT_COL(7) | 0xc00, 0xfffff8, 80);

        n = mDetail_num >= 6 ? 6 : mDetail_num;
        pDisp = DAT_004696f0[mNormal_no[mCursor_no]];
        for (i = 0; i <= mDetail_no;) {
            if (pDisp->no < 0)
                break;
            flg = get_career(Savedata, pDisp->no);
            if (flg == 0 && !(pDisp->attr & 1)) {
                pDisp++;
                continue;
            }
            i++;
            pDisp++;
        }
        pDisp--;

        i = 0;
        while (i < n) {
            if (pDisp->no < 0)
                break;
            num = get_career(Savedata, pDisp->no);
            new_flg = !((SAVEDATA_VIEW *)&DAT_00551c00)->Career[pDisp->no].flg;
            if (pDisp->no == 3)
                num += DAT_00552664;
            if (num == 0 && !(pDisp->attr & 1)) {
                pDisp++;
                continue;
            }
            if (pDisp->attr & 2) {
                if (mode == 1)
                    num = num / 100;
                else
                    num = (unsigned int)((float)num / 160.9344f);
            }
            x = mDetail_pos_x + 92;
            y = mDetail_pos_y + 170 + i * 28;
            switch (pDisp->mess_id) {
            case 0:
                mess_id = Configdata.mMess_type ? 3 : 0;
                break;
            case 1:
            default:
                mess_id = Configdata.mMess_type ? 9 : 8;
                break;
            }
            flg = 0;
            if (pDisp->attr & 0xfff8) {
                switch (mode) {
                case 2:
                    if (pDisp->attr & 8)
                        flg = 1;
                    break;
                case 5:
                    if (pDisp->attr & 0x10) {
                        flg = 1;
                    } else if (pDisp->attr & 0x100) {
                        flg = 1;
                        if (new_flg && num >= 100000)
                            flg = 2;
                    } else if (pDisp->attr & 0x200) {
                        flg = 1;
                        if (new_flg && num >= 10000000)
                            flg = 2;
                    }
                    break;
                case 4:
                    if (pDisp->attr & 0x20) {
                        flg = 1;
                    } else if ((pDisp->attr & 0x1c00) == 0x400) {
                        flg = 1;
                        if (new_flg && num >= 1000)
                            flg = 2;
                    } else if ((pDisp->attr & 0x1c00) == 0x800) {
                        flg = 1;
                        if (new_flg && num >= 10000)
                            flg = 2;
                    } else if ((pDisp->attr & 0x1c00) == 0xc00) {
                        flg = 1;
                        if (new_flg && num >= 100000)
                            flg = 2;
                    } else if ((pDisp->attr & 0x1c00) == 0x1000) {
                        flg = 1;
                        if (new_flg && num >= 1000000)
                            flg = 2;
                    } else if ((pDisp->attr & 0x1c00) == 0x1400) {
                        flg = 1;
                        if (new_flg && num >= 10000000)
                            flg = 2;
                    } else if ((pDisp->attr & 0x1c00) == 0x1800) {
                        flg = 2;
                        if (new_flg && num >= 100000)
                            flg = 3;
                    }
                    break;
                case 6:
                    if (pDisp->attr & 0x40) {
                        flg = 1;
                    } else if (pDisp->attr & 0x2000) {
                        flg = 1;
                        if (new_flg && num >= 1000)
                            flg = 2;
                    } else if (pDisp->attr & 0x4000) {
                        flg = 1;
                        if (new_flg && num >= 10000)
                            flg = 2;
                    }
                    break;
                case 7:
                    if (pDisp->attr & 0x80) {
                        flg = 1;
                    } else if (pDisp->attr & 0x8000) {
                        flg = 1;
                        if (new_flg && num >= 10000000)
                            flg = 2;
                    }
                    break;
                }
            }
            attr = FONT_COL(6 - flg) | 0xc00;
            mess_print(Message, pDisp->mess_no, mess_id, x, y, attr, 0xfffff8, 80);
            get_print_size(Message, size, pDisp->mess_no, mess_id, attr);
            if (!(pDisp->attr & 2)) {
                if (num >= 1000000)
                    x += 329;
                else if (num >= 100000)
                    x += 328;
                else if (num >= 1000)
                    x += 327;
                else if (num >= 10)
                    x += 326;
                else
                    x += 325;
                Num_print(num, x, y, 0x200c88, 0xfffff8, 80);
            } else if (mode == 1) {
                if (num >= 1000000)
                    num = 999999;
                if (num >= 100000)
                    x += 328;
                else if (num >= 1000)
                    x += 327;
                else if (num >= 10)
                    x += 326;
                else
                    x += 325;
                Num_print(num, x, y, 0x200c88, 0xfffff8, 80);
            } else {
                if (num >= 1000000)
                    num = 999999;
                x += 290;
                Num_print(num % 1000, (short)(x + 7), y, 0x130c88, 0xfffff8, 80);
                mess_print(Message, 651, Configdata.mMess_type ? 3 : 0, x, y, 0xc88, 0xfffff8, 80);
                if (num < 10000)
                    x = x - 1;
                Num_print(num / 1000, x, y, 0x200c88, 0xfffff8, 80);
            }
            if (new_flg) {
                x = mDetail_pos_x + size[2] - 146;
                y = y - 246;
                spr_gp_disp(Anm_spr, 15, 8, x, y, 0xfffff9, 3, rgba, 256, 256, 0);
                spr_gp_disp(Anm_spr, 16, 8, x, y, 0xfffff9, 3, 0x80808080, 256, 256, 0);
            }
            pDisp++;
            i++;
        }
        spr_gp_disp(Anm_spr, 4, 8, mDetail_pos_x, mDetail_pos_y, 0xfffff7, 3, 0x80808080, 256, 256, 0);
    }
    spr_gp_disp(Anm_spr, 2, 72, 0, 0, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
