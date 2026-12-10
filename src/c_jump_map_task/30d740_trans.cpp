// Recovered from c_jump_map_task.cpp: trans at 0x30d740, 656 bytes.
// group3 clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classJUMP_MAP_TASK::trans at 0x30d740, 656 bytes (c_jump_map_task.cpp).
// Draws the jump map: the highlighted area's name sprite, its caption in
// the current language (English only, while no fade is running), the
// selected area blinking with the fade alpha, every other area dimmed,
// and the map frame.

class classANM_SPR {
public:
    void work_trans(int);
    void get_spr_gp_size(int *, unsigned int, unsigned int, int);
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

struct JUMP_MAP_AREA {
    char pad0[4];
    unsigned short mSpr_no;         // +0x4
    char pad6[2];
};

class classJUMP_MAP_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    char pad2[6];
    classANM_SPR *mpSpr0;           // +0x8
    classANM_SPR *mpSpr1;           // +0xc
    JUMP_MAP_AREA *mpArea;          // +0x10
    char pad14[0x1a - 0x14];
    short m1a;                      // +0x1a
    short m1c;                      // +0x1c
    char pad1e[2];
    short m20;                      // +0x20
    void trans();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern short DAT_004f5742;

static inline int lang_sub()
{
    int l = DAT_00551404;
    if (l == 2)
        return 1;
    return l;
}

static inline unsigned char lang_get()
{
    int lang;
    if (!DAT_0055140f) {
        lang = lang_sub();
    } else {
        lang = 2;
    }
    return lang;
}

void classJUMP_MAP_TASK::trans()
{
    unsigned int no;
    unsigned int alpha;
    int size[4];
    int i;

    alpha = m20 + 64;
    alpha = alpha | (alpha << 8 | alpha << 16 | alpha << 24);
    no = mpArea[m1a].mSpr_no;
    mpSpr1->work_trans(-1);
    mpSpr0->get_spr_gp_size(size, no, 4, 1);
    size[0] += size[2] >> 1;
    size[1] += size[3] >> 1;
    size[1] += 32;
    mpSpr1->spr_gp_disp(no + 29, 4, 256, 224, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    if (lang_get() == 1 && DAT_004f5742 == 0) {
        no = mpArea[m1a].mSpr_no;
        DAT_004f0830.mess_print(no, DAT_0055140f ? 7 : 6, 256, 400,
                                (DAT_00551404 != 1 ? 187 : 170) | 0x2002000, 0xfffffc, 64);
    }
    mpSpr0->spr_gp_disp(no, 4, 256, 224, 0xfffff9, 3, alpha, 256, 256, 0);
    for (i = 0; i < m1c; i++) {
        mpSpr0->spr_gp_disp(mpArea[i].mSpr_no, 4, 256, 224, 0xfffff9, 3, 0x80606060, 256, 256, 0);
    }
    mpSpr0->spr_gp_disp(14, 4, 256, 224, 0xfffff9, 3, 0x80808080, 256, 256, 0);
}

#endif
