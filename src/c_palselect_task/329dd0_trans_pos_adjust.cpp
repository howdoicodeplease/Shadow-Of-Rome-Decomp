// Recovered from c_palselect_task.cpp: trans_pos_adjust at 0x329dd0, 628 bytes.
// group3 clean C

#ifndef RECOVERED_TRANS_POS_ADJUST_CPP
#define RECOVERED_TRANS_POS_ADJUST_CPP

// classPALSELECT_TASK::trans_pos_adjust at 0x329dd0, 628 bytes.
// Draws the screen-position adjust page of the 50/60 Hz select screen: the
// title, the two offset values and the two button captions right-aligned
// at x 414.

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

class classCONFIG {
public:
    void scrpos_trans(unsigned char mode);
};

class classPALSELECT_TASK {
public:
    char pad0[8];
    classANM_SPR *mpAnm_spr;          // +0x08
    char pad_c[0x13 - 0xc];
    signed char mCursor;              // +0x13
    void trans_pos_adjust();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern signed char DAT_00551405;
extern signed char DAT_00551406;
extern classCONFIG DAT_005557e0;
extern unsigned char DAT_0046ea50[];
extern unsigned char DAT_004b1510[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1520[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1528[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1530[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1538[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1558[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1560[] __attribute__((section(".sdata")));

static inline unsigned char lang_get()
{
    int lang;
    if (DAT_0055140f == 0) {
        lang = DAT_00551404;
        lang = (lang == 2) ? 1 : lang;
    }
    else {
        lang = 2;
    }
    return lang;
}

void classPALSELECT_TASK::trans_pos_adjust()
{
    struct {
        int size[2];
        short w;
    } size;
    short x;
    unsigned char *pLang;

    DAT_005557e0.scrpos_trans(0);
    DAT_004f0830.mess_print(DAT_004b1510[DAT_0046ea50[lang_get()]], 7, 256, 106, 0x2002088, 0xfffffc, 96);
    DAT_004f0830.mess_print((DAT_00551405 >> 1) + 134, 7, 243, 256, 0x2002088, 0xfffffc, 96);
    DAT_004f0830.mess_print((DAT_00551406 >> 1) + 134, 7, 266, 256, 0x2002088, 0xfffffc, 96);
    pLang = &DAT_0046ea50[lang_get()];
    x = 414;
    DAT_004f0830.get_print_size(size.size, DAT_004b1530[*pLang], 7, 0x2088);
    x -= size.w;
    DAT_004f0830.mess_print(DAT_004b1530[*pLang], 7, x, 358, 0x2088, 0xfffffc, 96);
    x -= 32;
    DAT_004f0830.get_print_size(size.size, DAT_004b1538[*pLang], 7, 0x2088);
    x -= size.w;
    DAT_004f0830.mess_print(DAT_004b1538[*pLang], 7, x, 358, 0x2088, 0xfffffc, 96);
}

#endif
