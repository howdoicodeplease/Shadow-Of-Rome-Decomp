// area0c7_prog  0x3dfb90  (308 bytes)  from area0c7.cpp
// area0c7_prog.  Fills one 8-float stack array: {-568, 285, 2956, 1, -700, 285,
// 2829, 1}.  A zero update runs area0c7_init, then the two torch 0c7
// controllers and fires se_call(0x10030c00, 3184, pos, 0, ...) and
// se_call(0x11030c00, 3185, pos + 4, 0, ...).  A non-zero update runs
// area0c7_main, the same two torch controllers and the same two se_calls with
// argument 4.  Both paths end with area0c7_parts_disp_set().
//
// The two vectors must be one float[8] with element stores (an array of two
// VEC4 locals gives a different frame and register allocation); pos + 4 is what
// makes MWCC keep the second pointer in s0.

class classAREA {
};

extern "C" void area0c7_init__FP9classAREA(classAREA *);
extern "C" void area0c7_main__FP9classAREA(classAREA *);
extern "C" void Torch_SE_Controler_0c7__Fi(int);
extern "C" void Torch_SE_Controler_0c7_49__Fi(int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void area0c7_parts_disp_set__Fv(void);

void area0c7_prog(classAREA *p, int a1)
{
    float pos[8];
    pos[0] = -568.0f;
    pos[1] = 285.0f;
    pos[2] = 2956.0f;
    pos[3] = 1.0f;
    pos[4] = -700.0f;
    pos[5] = 285.0f;
    pos[6] = 2829.0f;
    pos[7] = 1.0f;
    if (a1 == 0) {
        area0c7_init__FP9classAREA(p);
        Torch_SE_Controler_0c7__Fi(a1);
        Torch_SE_Controler_0c7_49__Fi(a1);
        se_call__FUiUiPfUiScUc(0x10030c00, 3184, pos, 0, 0, 0);
        se_call__FUiUiPfUiScUc(0x11030c00, 3185, pos + 4, 0, 0, 0);
    } else {
        area0c7_main__FP9classAREA(p);
        Torch_SE_Controler_0c7__Fi(a1);
        Torch_SE_Controler_0c7_49__Fi(a1);
        se_call__FUiUiPfUiScUc(0x10030c00, 3184, pos, 4, 0, 0);
        se_call__FUiUiPfUiScUc(0x11030c00, 3185, pos + 4, 4, 0, 0);
    }
    area0c7_parts_disp_set__Fv();
}
