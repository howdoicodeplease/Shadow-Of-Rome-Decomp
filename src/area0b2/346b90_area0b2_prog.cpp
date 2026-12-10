// area0b2_prog  0x346b90  (156 bytes)  from area0b2.cpp
// area0b2_prog.  A zero update switches on the short at 0x4be2e0: cases 0 and 1
// fire se_call(0x200c00, 2848, ...) then copy the 16-byte rodata vector at
// 0x46fa40 (float[4] = {-1009, 0, -4318, 1}) to the stack and pass it to
// se_call(0x90c00, 2848, ...).  A non-zero update runs area0b2_main.
//
// The vector must be a struct copy from the extern rodata symbol so MWCC emits
// retail's lq/sq pair; a plain float[4] initializer would inline the constants.
// The zero arm must be the last statement of an if/else so the non-zero call is
// placed out of line at the end.

class classAREA {
};

struct VEC4 {
    float f[4];
};

extern short DAT_004be2e0;
extern const VEC4 DAT_0046fa40;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void area0b2_main__FP9classAREA(classAREA *);

void area0b2_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        switch (DAT_004be2e0) {
        case 0:
        case 1:
            {
                se_call__FUiUiPfUiScUc(0x200c00, 2848, 0, 0, 0, 0);
                VEC4 pos = DAT_0046fa40;
                se_call__FUiUiPfUiScUc(0x90c00, 2848, pos.f, 0, 0, 0);
            }
            break;
        }
    } else {
        area0b2_main__FP9classAREA(p);
    }
}
