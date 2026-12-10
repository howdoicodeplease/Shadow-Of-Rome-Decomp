// area055_prog  0x2ef440  (184 bytes)  from area055.cpp
// area055_prog.  Builds the sound position (1657, 433, -3643, 1) and, for a
// zero argument, sets 0x5558d0 to 1 and fires se_call(0x8030c00, 1360, pos, 0,
// ...), else the same with argument 4; then updates the torch 055 controller
// with the argument.
//
// As in area054, the four floats must be individual element stores so MWCC
// emits the inline lui/ori/sw constants instead of a pooled lq/sq copy.

class classAREA {
};

extern unsigned int DAT_005558d0;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void Torch_SE_Controler_055__Fi(int);

void area055_prog(classAREA *p, int a1)
{
    float pos[4];
    pos[0] = 1657.0f;
    pos[1] = 433.0f;
    pos[2] = -3643.0f;
    pos[3] = 1.0f;
    if (a1 == 0) {
        DAT_005558d0 = 1;
        se_call__FUiUiPfUiScUc(0x8030c00, 1360, pos, 0, 0, 0);
        Torch_SE_Controler_055__Fi(a1);
        return;
    }
    se_call__FUiUiPfUiScUc(0x8030c00, 1360, pos, 4, 0, 0);
    Torch_SE_Controler_055__Fi(a1);
}
