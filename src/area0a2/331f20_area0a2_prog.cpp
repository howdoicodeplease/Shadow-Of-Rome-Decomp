// area0a2_prog  0x331f20  (316 bytes)  from area0a2.cpp
// area0a2_prog.  A zero update switches on the short at 0x4be2e0: case 1
// clears bit 30 of 0x552234 and clears bit 1 of the +4 u16 of the ACT_ATR
// entry for key 9; the default sets that bit; case 3 sets the bit and picks the
// gp int at 0x4b1e58 as 3750 when the u16 at 0x552b30 is below 450, else 2610.
// All keys use data_get(0x4e8080, 9, 0, 1).  The function then fires
// se_call(0x290c00, 2592, ...).  A non-zero update runs area0a2_main.
//
// case 3 must be listed after default so its body is the one that falls through
// into the se_call; the gp value uses an explicit if/else (the ternary emits the
// inverted branch shape).  gp-relative 0x4b1e58 needs --gp 0x4b8a70.

class classAREA {
};

struct ACT_DATA {
    char pad0[4];
    unsigned short m4;
};

extern unsigned char DAT_004e8080[];
extern unsigned int DAT_00552234;
extern unsigned short DAT_00552b30;
extern short DAT_004be2e0;
extern int DAT_004b1e58 __attribute__((section(".sdata")));

extern "C" ACT_DATA *data_get__12classACT_ATRFUcUcUc(void *, unsigned char,
                                                      unsigned char,
                                                      unsigned char);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void area0a2_main__FP9classAREA(classAREA *);

void area0a2_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        switch (DAT_004be2e0) {
        case 1:
            DAT_00552234 &= ~0x40000000;
            {
                ACT_DATA *t = data_get__12classACT_ATRFUcUcUc(
                    DAT_004e8080, 9, 0, 1);
                if (t != 0) {
                    t->m4 &= ~2;
                }
            }
            break;
        default:
            {
                ACT_DATA *t = data_get__12classACT_ATRFUcUcUc(
                    DAT_004e8080, 9, 0, 1);
                if (t != 0) {
                    t->m4 |= 2;
                }
            }
            break;
        case 3:
            {
                ACT_DATA *t = data_get__12classACT_ATRFUcUcUc(
                    DAT_004e8080, 9, 0, 1);
                if (t != 0) {
                    t->m4 |= 2;
                }
                if (DAT_00552b30 < 450) {
                    DAT_004b1e58 = 3750;
                } else {
                    DAT_004b1e58 = 2610;
                }
            }
            break;
        }
        se_call__FUiUiPfUiScUc(0x290c00, 2592, 0, 0, 0, 0);
        return;
    }
    area0a2_main__FP9classAREA(p);
}
