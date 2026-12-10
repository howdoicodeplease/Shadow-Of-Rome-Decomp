// area064_prog  0x320a90  (240 bytes)  from area064.cpp
// area064_prog.  A zero update switches on the short at 0x4be2e0: cases 0 and 3
// fire se_call(0x2e0c00, 1600, ...) and then the torch 064 controller.  A
// non-zero update switches on the same short: case 0, when the byte at
// 0x552512 is set, clears it, raises 0x8000 of 0x4ea16c and calls
// Se_kill(0x2e0c00, 1600) before the torch controller; case 3 just runs the
// torch controller.
//
// Both switches must be the last statement of an if/else arm so the zero-path
// default and break land directly on the epilogue (an if plus trailing return
// makes the default jump to the return's branch instead).

class classAREA {
};

extern unsigned char DAT_00552512;
extern unsigned int DAT_004ea16c;
extern short DAT_004be2e0;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void Torch_SE_Controler_064__Fi(int);
extern "C" void Se_kill__FUiUi(unsigned int, unsigned int);

void area064_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        switch (DAT_004be2e0) {
        case 0:
        case 3:
            se_call__FUiUiPfUiScUc(0x2e0c00, 1600, 0, 0, 0, 0);
            Torch_SE_Controler_064__Fi(a1);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_00552512 != 0) {
                DAT_00552512 = 0;
                DAT_004ea16c |= 0x8000;
                Se_kill__FUiUi(0x2e0c00, 1600);
            }
            Torch_SE_Controler_064__Fi(a1);
            break;
        case 3:
            Torch_SE_Controler_064__Fi(a1);
            break;
        }
    }
}
