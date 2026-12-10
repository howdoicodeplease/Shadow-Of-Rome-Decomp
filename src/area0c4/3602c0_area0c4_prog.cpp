// area0c4_prog  0x3602c0  (252 bytes)  from area0c4.cpp
// area0c4_prog.  A zero update clears the gp-relative weapon relation, then
// switches on the byte at 0x4be2f4: 0 and 1 call unit_call(0x4e7ce0, 4, 194, 0
// or 1).  It then fires se_call(0x360c00, 3136, ...), builds the position
// (-2573, 27, 264, 1) with element stores, fires se_call(0x2360c00, 3137, pos,
// ...) and sets the COLOSSEUM battle mode 6.  A non-zero update runs
// area0c4_main.
//
// gp-relative: HIT_MAN at 0x4b1c08 with --gp 0x4b8a70.  The four floats are
// individual element assignments so MWCC emits retail's inline sw constants.

class classAREA {
};

extern unsigned char DAT_004b1c08 __attribute__((section(".sdata")));
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_0055f830[];

extern "C" void area0c4_main__FP9classAREA(classAREA *);
extern "C" void relation_weapon_type_set__12classHIT_MANFi(void *, int);
extern "C" void unit_call__14classENEMY_MANFiii(void *, int, int, int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void battle_ctrl_set__14classCOLOSSEUMFi(void *, int);

void area0c4_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        relation_weapon_type_set__12classHIT_MANFi(&DAT_004b1c08, 0);
        unsigned char v = DAT_004be2f4;
        if (v == 0) {
            unit_call__14classENEMY_MANFiii(DAT_004e7ce0, 4, 194, 0);
        } else if (v == 1) {
            unit_call__14classENEMY_MANFiii(DAT_004e7ce0, 4, 194, 1);
        }
        se_call__FUiUiPfUiScUc(0x360c00, 3136, 0, 0, 0, 0);
        float pos[4];
        pos[0] = -2573.0f;
        pos[1] = 27.0f;
        pos[2] = 264.0f;
        pos[3] = 1.0f;
        se_call__FUiUiPfUiScUc(0x2360c00, 3137, pos, 0, 0, 0);
        battle_ctrl_set__14classCOLOSSEUMFi(DAT_0055f830, 6);
    } else {
        area0c4_main__FP9classAREA(p);
    }
}
