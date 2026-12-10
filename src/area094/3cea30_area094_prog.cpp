// area094_prog  0x3cea30  (320 bytes)  from area094.cpp
// area094_prog.  A zero update, for scene number get_scene_no(0x551c00,
// 0x4be2e8) == 1, raises bit 20 of 0x552234 when the scene byte at 0x552505 is
// 67, raises bit 21 for the same test, runs the torch 094 controller and fires
// se_call(0x200c00, 2368, ...).  A non-zero update, again for scene number 1,
// runs act_atr_check(0x4e8080, 0, 5, 0, 255), raises 0x8000 of 0x4ea16c on a
// pass and runs the torch controller.
//
// The scene byte must be volatile so the second ==67 test reloads it (retail
// has two lbu); without it MWCC CSEs the second load and the function is 8
// bytes short.  Each scene-number guard is a single-case switch in its own
// if/else arm.

class classAREA {
};

class classSAVEDATA {
};

extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
extern volatile unsigned char DAT_00552505;
extern unsigned int DAT_00552234;
extern unsigned char DAT_004e8080[];
extern unsigned int DAT_004ea16c;

extern "C" unsigned short get_scene_no__13classSAVEDATAFUs(classSAVEDATA *,
                                                           unsigned short);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);
extern "C" void Torch_SE_Controler_094__Fi(int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

void area094_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        switch (get_scene_no__13classSAVEDATAFUs(&DAT_00551c00,
                                                 DAT_004be2e8)) {
        case 1:
            if (DAT_00552505 == 67) {
                DAT_00552234 |= 0x100000;
            }
            if (DAT_00552505 == 67) {
                DAT_00552234 |= 0x200000;
            }
            Torch_SE_Controler_094__Fi(a1);
            se_call__FUiUiPfUiScUc(0x200c00, 2368, 0, 0, 0, 0);
            break;
        }
    } else {
        switch (get_scene_no__13classSAVEDATAFUs(&DAT_00551c00,
                                                 DAT_004be2e8)) {
        case 1:
            if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, 0,
                                                       255) != 0) {
                DAT_004ea16c |= 0x8000;
            }
            Torch_SE_Controler_094__Fi(a1);
            break;
        }
    }
}
