// area0c8_prog  0x3de810  (320 bytes)  from area0c8.cpp
// area0c8_prog.  A zero update runs area0c6_lamp_fall_init, fires
// se_call(0x380c00, 3200, ...), enables quake (0, 0, 4096, 60) on the screen
// effect at 0x4e6980, sets the gp flag byte 0x4b2008 to 1 and runs the sailorman
// 0c8 controller.  A non-zero update, while that gp flag is set, builds the
// vector {-2207, 314, 715, 1}, fires se_call(0x540c00, 3201, pos, 0, ...) and
// clears the flag; then act_atr_check(0x4e8080, 0, 5, 4, 255) chooses between
// area_jump_req_set(0x4ea0d0, 1, 201, 0, 0) and the two lamp-fall checks, and
// finally runs the sailorman controller.
//
// gp-relative: the flag at 0x4b2008 needs --gp 0x4b8a70.  The position floats
// are element stores so MWCC emits the inline sw constants.

class classAREA {
};

class classSCREEN_EFFECT {
};

extern classSCREEN_EFFECT DAT_004e6980;
extern unsigned char DAT_004e8080[];
extern classAREA DAT_004ea0d0;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004b2008 __attribute__((section(".sdata")));

extern "C" void area0c6_lamp_fall_init__Fv(void);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void quake_on__18classSCREEN_EFFECTFUcUsUsUs(classSCREEN_EFFECT *,
                                                        unsigned char,
                                                        unsigned short,
                                                        unsigned short,
                                                        unsigned short);
extern "C" void Sailorman_SE_Controler_0c8__Fi(int);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);
extern "C" void area_jump_req_set__9classAREAFUcUsUcUc(
    classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void area0c6_lamp_fall_check__FUc(unsigned char);

void area0c8_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        area0c6_lamp_fall_init__Fv();
        se_call__FUiUiPfUiScUc(0x380c00, 3200, 0, 0, 0, 0);
        quake_on__18classSCREEN_EFFECTFUcUsUsUs(&DAT_004e6980, 0, 0, 4096, 60);
        DAT_004b2008 = 1;
        Sailorman_SE_Controler_0c8__Fi(a1);
        return;
    }
    if (DAT_004b2008 != 0) {
        float pos[4];
        pos[0] = -2207.0f;
        pos[1] = 314.0f;
        pos[2] = 715.0f;
        pos[3] = 1.0f;
        se_call__FUiUiPfUiScUc(0x540c00, 3201, pos, 0, 0, 0);
        DAT_004b2008 = 0;
    }
    if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, 4, 255) !=
        0) {
        area_jump_req_set__9classAREAFUcUsUcUc(&DAT_004ea0d0, 1, 201, 0, 0);
    } else {
        area0c6_lamp_fall_check__FUc(0);
        area0c6_lamp_fall_check__FUc(1);
    }
    Sailorman_SE_Controler_0c8__Fi(a1);
}
