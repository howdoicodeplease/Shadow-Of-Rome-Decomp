// Recovered from c_palselect_task.cpp: trans_start_menu at 0x32a050, 748 bytes.
// group3 clean C

#ifndef RECOVERED_TRANS_START_MENU_CPP
#define RECOVERED_TRANS_START_MENU_CPP

// classPALSELECT_TASK::trans_start_menu at 0x32a050, 748 bytes.
// Draws the start menu of the 50/60 Hz select screen: the two choices
// (the selected one bright, the other dim) for the current language, the
// frame sprite, and the two button captions right-aligned at x 414.

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

class classPALSELECT_TASK {
public:
    char pad0[8];
    classANM_SPR *mpAnm_spr;          // +0x08
    char pad_c[0x13 - 0xc];
    signed char mCursor;              // +0x13
    void trans_start_menu();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0046ea50[];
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

void classPALSELECT_TASK::trans_start_menu()
{
    struct {
        int size[2];
        short w;
    } size;
    short x;
    unsigned char *pLang;
    unsigned int col;

    col = (mCursor == 0) ? 0x80808080 : 0x80404040;
    mpAnm_spr->spr_gp_disp(DAT_004b1558[DAT_0046ea50[lang_get()]], 8, 0, 0, 0xfffff9, 3, col, 256, 256, 0);
    if (mCursor == 1) {
        col = 0x80808080;
    } else {
        col = 0x80404040;
    }
    mpAnm_spr->spr_gp_disp(DAT_004b1560[DAT_0046ea50[lang_get()]], 8, 0, 0, 0xfffff9, 3, col, 256, 256, 0);
    mpAnm_spr->spr_gp_disp(28, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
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
