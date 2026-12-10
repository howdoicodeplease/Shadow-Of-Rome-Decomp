// area0bd_prog  0x3ec0d0  (192 bytes)  from area0bd.cpp
// area0bd_prog.  A zero update places the virtual wall (0, 299, -210, -609,
// short 0, 60, 180, 120, 0) and, while the short at 0x4be2e0 is zero, fires
// se_call(0x260c00, 3024, ...); then it updates the torch 0bd controller.  A
// non-zero update only updates the torch controller.
//
// The torch call is duplicated per arm in the source: that gives retail's
// inline zero-path call plus the out-of-line copy reached by the bnez prologue.
// The se_call guard is a single-case switch so it compiles to `beqz body;
// b torch; body:`, as retail does.

class classAREA {
};

extern short DAT_004be2e0;

extern "C" void Virtual_wall_set__Fifffsfffi(int, float, float, float,
                                             short, float, float, float,
                                             int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void Torch_SE_Controler_0bd__Fi(int);

void area0bd_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        Virtual_wall_set__Fifffsfffi(0, 299.0f, -210.0f, -609.0f, 0, 60.0f,
                                     180.0f, 120.0f, 0);
        switch (DAT_004be2e0) {
        case 0:
            se_call__FUiUiPfUiScUc(0x260c00, 3024, 0, 0, 0, 0);
            break;
        }
        Torch_SE_Controler_0bd__Fi(a1);
        return;
    }
    Torch_SE_Controler_0bd__Fi(a1);
}
