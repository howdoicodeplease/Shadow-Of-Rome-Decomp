// area0e2_prog  0x39c5b0  (196 bytes)  from area0e2.cpp
// area0e2_prog.  With a zero argument it fires se_call(0x200c00, 3616, ...).
// Otherwise it requires act_atr_check on the global ACT_ATR at 0x4e8080
// (params 1,5,0,255); then, when bit 30 of the word at 0x552234 is set, queues
// message 730 (third argument 3 when 0x55140f is non-zero, else 0), else sets
// bit 0x8000 of the flag word at 0x4ea16c.
//
// Address traps: the ACT_ATR object is 0x4e8080 (`lui 0x4f` + `-32640`) and the
// queue object is 0x4f0830 (`lui 0x4f` + 2096).  The third message argument is a
// movz ternary (`f != 0 ? 3 : 0`).

class classAREA {
};

extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004f0830[];
extern unsigned int DAT_00552234;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_004ea16c;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);
extern "C" void queue__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                            unsigned int);

void area0e2_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        se_call__FUiUiPfUiScUc(0x200c00, 3616, 0, 0, 0, 0);
        return;
    }
    if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 1, 5, 0,
                                               255) == 0) {
        return;
    }
    if ((DAT_00552234 & 0x40000000) != 0) {
        unsigned char f = DAT_0055140f;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 730,
                                    (unsigned char)(f != 0 ? 3 : 0), 0);
        return;
    }
    DAT_004ea16c |= 0x8000;
}
