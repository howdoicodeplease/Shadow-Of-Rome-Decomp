// area091_prog  0x3bb7e0  (304 bytes)  from area091.cpp
// area091_prog.  A zero update raises bit 20 of 0x552234 when the u16 at
// 0x552b30 is >= 433 and the scene byte at 0x552505 is 59; then, when
// get_scene_no(0x551c00, 0x4be2e8) == 1, it fires se_call(0x420c00, 2320, ...)
// and the torch 091 controller.  A non-zero update, again for scene number 1,
// runs act_atr_check(0x4e8080, 0, 5, 0, 255), raises 0x8000 of 0x4ea16c on a
// pass, and then runs the torch controller.
//
// Each scene-number guard is a single-case switch so it compiles to retail's
// `beq body; b end; body:` layout, and the two switches must sit in opposite
// if/else arms so their breaks land directly on the epilogue.

class classAREA {
};

class classSAVEDATA {
};

extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_00552b30;
extern unsigned char DAT_00552505;
extern unsigned int DAT_00552234;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004e8080[];
extern unsigned int DAT_004ea16c;

extern "C" unsigned short get_scene_no__13classSAVEDATAFUs(classSAVEDATA *,
                                                           unsigned short);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);
extern "C" void func0x3bb5e0(int);

void area091_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        if (DAT_00552b30 >= 433 && DAT_00552505 == 59) {
            DAT_00552234 |= 0x100000;
        }
        switch (get_scene_no__13classSAVEDATAFUs(&DAT_00551c00,
                                                 DAT_004be2e8)) {
        case 1:
            se_call__FUiUiPfUiScUc(0x420c00, 2320, 0, 0, 0, 0);
            func0x3bb5e0(a1);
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
            func0x3bb5e0(a1);
            break;
        }
    }
}
