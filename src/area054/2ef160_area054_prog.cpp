// area054_prog  0x2ef160  (184 bytes)  from area054.cpp
// area054_prog.  Builds the sound position (-3421, 204, -3818, 1) and, for a
// zero argument, fires se_call(0x30c00, 1349, pos, 0, ...), else the same with
// argument 4; then updates the torch and burn 054 controllers with the argument.
//
// The four floats must be stored as individual element assignments
// (`pos[0] = ...; ...`) rather than an aggregate initializer: the initializer
// makes MWCC place the vector in the function's constant pool and copy it with
// `lq`/`sq` (8 bytes short), while element stores give retail's inline
// lui/ori/sw sequence.

class classAREA {
};

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void Torch_SE_Controler_054__Fi(int);
extern "C" void Burn_SE_Controler_054__Fi(int);

void area054_prog(classAREA *p, int a1)
{
    float pos[4];
    pos[0] = -3421.0f;
    pos[1] = 204.0f;
    pos[2] = -3818.0f;
    pos[3] = 1.0f;
    if (a1 == 0) {
        se_call__FUiUiPfUiScUc(0x30c00, 1349, pos, 0, 0, 0);
        Torch_SE_Controler_054__Fi(a1);
        Burn_SE_Controler_054__Fi(a1);
        return;
    }
    se_call__FUiUiPfUiScUc(0x30c00, 1349, pos, 4, 0, 0);
    Torch_SE_Controler_054__Fi(a1);
    Burn_SE_Controler_054__Fi(a1);
}
