// Recovered from c_omake_task.cpp: trans_top at 0x3fb290, 1104 bytes.
// Fable clean C

// classOMAKE_TASK::trans_top at 0x3fb290, 1104 bytes.

#ifndef RECOVERED_TRANS_TOP_CPP
#define RECOVERED_TRANS_TOP_CPP

#include "include/vu0.h"

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};
class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};
class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};
class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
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

struct OMAKE_TBL {
    short mFlag_no;                 // +0x0
    short mSpr_no;                  // +0x2
    short _pad_4;
    short mName;                    // +0x6
    short mMess;                    // +0x8
    short mMess_lock;               // +0xa
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;
    unsigned char _pad_5[10];
    unsigned char mMess_type;
    unsigned char _pad_10[8];
    unsigned int mOmake_flg[8];     // +0x18
};

class classOMAKE_TASK {
public:
    unsigned char _pad_0[0xfb8];
    classANM_SPR *mpSpr;            // +0xfb8
    signed char mSelect;            // +0xfbc
    void trans_top(void);
};

extern classCONFIGDATA Configdata;
extern OMAKE_TBL DAT_00494b50[];
extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern classMESSAGE DAT_004f0830;


#define System DAT_004ea140
#define Prim_ot DAT_004f0800
#define Message DAT_004f0830
#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define FLAG_CHK(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1f)))

static inline int omake_flag(unsigned int no)
{
    return Configdata.mOmake_flg[no >> 5] & (1 << (no & 0x1f));
}

static inline unsigned char mess_col(unsigned char a, unsigned char b)
{
    return Configdata.mLanguage != 1 ? b : a;
}

static inline unsigned int mess_col2(unsigned int attr)
{
    return (Configdata.mLanguage != 1 ? 0x88 : 0x77) | attr;
}

static inline unsigned int mess_col3(unsigned int attr)
{
    unsigned int c;
    if (Configdata.mLanguage != 1) c = 0x88; else c = 0x77;
    return c | attr;
}

static inline short omake_name(OMAKE_TBL *p)
{
    if (p->mFlag_no >= 0) {
        if (omake_flag(p->mFlag_no))
            return p->mName;
        return 600;
    }
    return p->mName;
}

static inline short omake_open(OMAKE_TBL *p)
{
    if (p->mFlag_no >= 0) {
        if (omake_flag(p->mFlag_no))
            return 1;
        return 0;
    }
    return 1;
}

static inline void item_print(short id, short y, unsigned int col)
{
    Message.mess_print(id, MESS_FLAG, 190, y, col, 0xfffff7, 80);
}

void classOMAKE_TASK::trans_top(void)
{
    OMAKE_TBL * pOmake;
    TILE * pCursor;
    sceVu0IVECTOR size;
    short flg;
    short mess_id;
    short i;
    short x;
    short y;

    pCursor = (TILE *)System.packet_malloc(32);
    if (pCursor) {
        y = mSelect * 22 + 111;
        pCursor->Tag = 0x80000000;
        pCursor->Attribute = 0x14180246;
        pCursor->Xy0 = 0x7520 | (y + 3872) << 19;
        pCursor->Z0 = 0xfffff6;
        pCursor->Xy1 = 0x82a0 | (y + 3895) << 19;
        pCursor->Z1 = 0xfffff6;
        pCursor->Attribute |= 0x34000;
        pCursor->Fix = 56;
        pCursor->Rgba = 0x2f404040;
        Prim_ot.entry(pCursor, 3);
    }
    for (i = 0; i < 8; i++) {
        pOmake = &DAT_00494b50[i];
        y = i * 22 + 122;
        item_print(omake_name(pOmake), y, mess_col2(0x2000c00));
    }
    Message.get_print_size(size, 679, MESS_FLAG, 0xc88);
    x = 410 - size[2];
    Message.mess_print(679, MESS_FLAG, x, 375, 0xc88, 0xfffff7, 80);
    pOmake = &DAT_00494b50[mSelect];
    flg = omake_open(pOmake);
    if (flg) {
        Message.get_print_size(size, 682, MESS_FLAG, 0xc88);
        x -= (short)(size[2] + 35);
        Message.mess_print(682, MESS_FLAG, x, 375, 0xc88, 0xfffff7, 80);
        if (pOmake->mSpr_no > 0) {
            x = 256;
            y = 256;
            if (pOmake->mSpr_no == 4) {
                x--;
                y--;
            }
            mpSpr->spr_gp_disp(pOmake->mSpr_no, 76, x, y, 0xfffff7, 3, 0x80808080, 256, 256, 0);
        }
        mess_id = pOmake->mMess;
    } else {
        mess_id = pOmake->mMess_lock;
    }
    Message.mess_print(mess_id, MESS_FLAG, 75, 305, mess_col2(0xc00), 0xfffff7, 80);
    mpSpr->spr_gp_disp(0, 76, 256, 256, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
