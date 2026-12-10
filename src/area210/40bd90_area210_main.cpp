// Recovered from area210.cpp: area210_main at 0x40bd90, 204 bytes.
// area210_main: local table init from .sdata needs -sdatathreshold=8 + .data externs

#ifndef RECOVERED_AREA210_MAIN_CPP
#define RECOVERED_AREA210_MAIN_CPP

class classAREA;

class classWATER_SURFACE {
public:
    void disp_off();
    void disp_on();
};

class classWATER {
public:
    classWATER_SURFACE *get_water(classWATER_SURFACE *);
};

extern classWATER DAT_005558a0 __attribute__((section(".data")));
extern unsigned short DAT_0053e320 __attribute__((section(".data")));

struct A210_EFC_CHG {
    unsigned short frame;
    unsigned char mode;
};

void area210_main(classAREA *)
{
    A210_EFC_CHG a210_efc_chg_tbl[2] = {{210, 0}, {410, 1}};
    classWATER_SURFACE *pWsf;
    unsigned short frame;
    int i;

    frame = DAT_0053e320;
    for (i = 0; i < 2; i++) {
        pWsf = 0;
        if (frame == a210_efc_chg_tbl[i].frame) {
            do {
                pWsf = DAT_005558a0.get_water(pWsf);
                if (pWsf) {
                    switch (a210_efc_chg_tbl[i].mode) {
                    case 0:
                        pWsf->disp_off();
                        break;
                    case 1:
                        pWsf->disp_on();
                        break;
                    }
                }
            } while (pWsf);
        }
    }
}

#endif
