// area013_prog  0x347ea0  (212 bytes)  from area013.cpp
// area013_prog.  Copies the rodata vector at 0x46fa60 (float[4] = {1144, 0,
// -748, 1}) to the stack, then switches on rno: case 0 fires se_call(0x100c00,
// 304, pos, 0, ...), case 1 the same with argument 4.  Only when rno is zero
// does it set the area byte at +0x3b to 1 and fire se_call(0x200c00, 304, 0,
// ...).
//
// The vector must be a struct copy from the extern rodata symbol so MWCC emits
// retail's lq/sq pair.

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;
};

struct VEC4 {
    float f[4];
};

extern const VEC4 DAT_0046fa60;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

void area013_prog(classAREA *p, int rno)
{
    VEC4 pos = DAT_0046fa60;
    switch (rno) {
    case 0:
        se_call__FUiUiPfUiScUc(0x100c00, 304, pos.f, 0, 0, 0);
        break;
    case 1:
        se_call__FUiUiPfUiScUc(0x100c00, 304, pos.f, 4, 0, 0);
        break;
    }
    if (rno == 0) {
        p->m3b = 1;
        se_call__FUiUiPfUiScUc(0x200c00, 304, 0, 0, 0, 0);
    }
}
