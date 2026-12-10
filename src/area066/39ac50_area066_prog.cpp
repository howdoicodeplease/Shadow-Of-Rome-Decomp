// area066_prog  0x39ac50  (192 bytes)  from area066.cpp
// area066_prog.  Copies the rodata vector at 0x481b10 (float[4] = {1869, 0,
// -393, 1}) to the stack, then switches on rno: case 0 fires se_call(0x90c00,
// 1633, pos, 0, ...) and case 1 the same with argument 4.  Only when rno is
// zero does it additionally fire se_call(0x2e0c00, 1632, 0, ...).
//
// The vector must be a struct copy from the extern rodata symbol so MWCC emits
// retail's lq/sq pair.

class classAREA {
};

struct VEC4 {
    float f[4];
};

extern const VEC4 DAT_00481b10;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

void area066_prog(classAREA *p, int rno)
{
    VEC4 pos = DAT_00481b10;
    switch (rno) {
    case 0:
        se_call__FUiUiPfUiScUc(0x90c00, 1633, pos.f, 0, 0, 0);
        break;
    case 1:
        se_call__FUiUiPfUiScUc(0x90c00, 1633, pos.f, 4, 0, 0);
        break;
    }
    if (rno == 0) {
        se_call__FUiUiPfUiScUc(0x2e0c00, 1632, 0, 0, 0, 0);
    }
}
