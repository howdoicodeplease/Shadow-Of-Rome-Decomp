// area0e8_prog  0x3164b0  (328 bytes)  from area0e8.cpp
// area0e8_prog.  A zero update raises bit 20 of 0x552234 when 0x552505 is 17,
// then while the short at 0x4be2e0 is zero fires se_call(0x2e0c00, 3712, ...)
// and the torch 0e8 controller.  Otherwise, again while 0x4be2e0 is zero, it
// checks the area object byte at 0x4ea0d0 and then act_atr_check on the global
// ACT_ATR at 0x4e8080 (0,5,0,255): a pass raises 0x8000 of 0x4ea16c, a fail
// with 0x4f573e == 5 calls area_jump_req_set(0x4ea0d0, 4, 15, 0, 255); the tail
// re-checks 0x4be2e0 and runs the torch controller when it is still zero.
//
// Each 0x4be2e0 guard must be a single-case switch whose branch is the last
// statement of its if/else arm: that gives retail's `beqz body; b epilogue`
// layout and makes both paths branch straight to the epilogue.

class classAREA {
public:
    unsigned char m0;
};

extern classAREA DAT_004ea0d0;
extern unsigned char DAT_004e8080[];
extern short DAT_004f573e;
extern unsigned char DAT_00552505;
extern unsigned int DAT_00552234;
extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void Torch_SE_Controler_0e8__Fi(int);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);
extern "C" void area_jump_req_set__9classAREAFUcUsUcUc(
    classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area0e8_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        if (DAT_00552505 == 17) {
            DAT_00552234 |= 0x100000;
        }
        switch (DAT_004be2e0) {
        case 0:
            se_call__FUiUiPfUiScUc(0x2e0c00, 3712, 0, 0, 0, 0);
            Torch_SE_Controler_0e8__Fi(a1);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_004ea0d0.m0 == 0) {
                if (act_atr_check__12classACT_ATRFUcUcUcUc(
                        DAT_004e8080, 0, 5, 0, 255) != 0) {
                    DAT_004ea16c |= 0x8000;
                } else if (DAT_004f573e == 5) {
                    area_jump_req_set__9classAREAFUcUsUcUc(&DAT_004ea0d0, 4,
                                                           15, 0, 255);
                }
            }
            switch (DAT_004be2e0) {
            case 0:
                Torch_SE_Controler_0e8__Fi(a1);
                break;
            }
            break;
        }
    }
}
