// Recovered from c_palselect_task.cpp: trans_main at 0x329b90, 572 bytes.
// classPALSELECT_TASK::trans_main; rodata 0x4a1160

#ifndef RECOVERED_TRANS_MAIN_CPP
#define RECOVERED_TRANS_MAIN_CPP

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
    unsigned char mRno0;              // +0x00
    unsigned char mRno1;              // +0x01
    char pad2[6];
    classANM_SPR *mpAnm_spr;          // +0x08
    char pad_c[0x11 - 0xc];
    signed char mLang;                // +0x11
    char pad_12[0x1a - 0x12];
    unsigned char mDisp;              // +0x1a
    void trans_main(void);
    void trans_freq_select(void);
    void trans_freq_test(void);
    void trans_alert_disp(void);
    void trans_start_menu(void);
    void trans_pos_adjust(void);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0046ea50[];
extern unsigned char DAT_004b14f0[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b14f8[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1500[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1538[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1540[] __attribute__((section(".sdata")));

void classPALSELECT_TASK::trans_main(void)
{
    struct {
        int size[2];
        short w;
    } size;
    short x;
    unsigned char *pLang;

    if (mDisp) {
        switch (mRno1) {
        case 1:
            if (mLang >= 5) {
                DAT_004f0830.mess_print(DAT_004b14f8[mLang], 7, 100, 80, 0x2eaa, 0xfffffc, 96);
            }
            DAT_004f0830.mess_print(DAT_004b1500[mLang], 7, 100, 100, 0x2eaa, 0xfffffc, 96);
            mpAnm_spr->spr_gp_disp(DAT_004b1540[mLang], 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
            mpAnm_spr->spr_gp_disp(0, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
            pLang = &DAT_0046ea50[DAT_004b14f0[mLang]];
            x = 414;
            DAT_004f0830.get_print_size(size.size, DAT_004b1538[*pLang], 7, 0x2088);
            x -= size.w;
            DAT_004f0830.mess_print(DAT_004b1538[*pLang], 7, x, 358, 0x2088, 0xfffffc, 96);
            break;
        case 2:
            trans_freq_select();
            break;
        case 3:
            trans_freq_test();
            break;
        case 5:
            trans_alert_disp();
            break;
        case 6:
            trans_start_menu();
            break;
        case 7:
            trans_pos_adjust();
            break;
        }
    }
}

#endif
