// Recovered from c_palselect_task.cpp: trans_freq_select at 0x32a5f0, 1292 bytes.
// DWARF lists no pLang local: keep the lang_get result in int lang and index DAT_0046ea50[lang] at each use; constants then colour s2(0x80808080)/s1(0xfffff9) and the pointer s0

#ifndef RECOVERED_TRANS_FREQ_SELECT_CPP
#define RECOVERED_TRANS_FREQ_SELECT_CPP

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
    classANM_SPR *mpAnm_spr;
    char padc[0x12 - 0xc];
    signed char mFreq;
    void trans_freq_select();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0046ea50[];
extern unsigned char DAT_004b1520[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1528[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1530[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1538[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1548[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1550[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1568[] __attribute__((section(".sdata")));
extern unsigned char DAT_0046ea60[][7];
extern unsigned char DAT_0046ea80[][4];
extern unsigned char DAT_00551402;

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

void classPALSELECT_TASK::trans_freq_select()
{
    struct {
        int size[2];
        short w;
    } size;
    short x;

    DAT_004f0830.mess_print(DAT_0046ea60[mFreq][DAT_0046ea50[lang_get()]], 7, 100, 300, 0x2e88, 0xfffffc, 96);
    if (DAT_00551402 == 1)
        mpAnm_spr->spr_gp_disp(DAT_004b1548[DAT_0046ea50[lang_get()]], 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    else
        mpAnm_spr->spr_gp_disp(DAT_004b1550[DAT_0046ea50[lang_get()]], 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    mpAnm_spr->spr_gp_disp(DAT_0046ea80[DAT_0046ea50[lang_get()]][mFreq], 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    if (DAT_004b1568[DAT_0046ea50[lang_get()]] != 0xff)
        mpAnm_spr->spr_gp_disp(DAT_004b1568[DAT_0046ea50[lang_get()]], 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
    int lang = lang_get();
    x = 414;
    DAT_004f0830.get_print_size(size.size, DAT_004b1530[DAT_0046ea50[lang]], 7, 0x2088);
    x -= size.w;
    DAT_004f0830.mess_print(DAT_004b1530[DAT_0046ea50[lang]], 7, x, 358, 0x2088, 0xfffffc, 96);
    x -= 32;
    DAT_004f0830.get_print_size(size.size, DAT_004b1538[DAT_0046ea50[lang]], 7, 0x2088);
    x -= size.w;
    DAT_004f0830.mess_print(DAT_004b1538[DAT_0046ea50[lang]], 7, x, 358, 0x2088, 0xfffffc, 96);
    mpAnm_spr->spr_gp_disp(6, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
}

#endif
