// area021_prog  0x316100  (396 bytes)  from area021.cpp
// area021_prog.  Only the zero update does work: it sets the area byte at +0x3b
// to 1, then, while the short at 0x4be2e0 is zero, edits bit 1 of the +4 u16 of
// four ACT_ATR entries (keys 5,2 first, then 3 and 9 in the branch selected by
// get_scene_no(0x551c00, 32) > 0), and finally fires se_call(0x200c00, 528,
// ...).  A non-zero update returns immediately.
//
// The 0x4be2e0 guard is a single-case switch placed directly before the se_call:
// its break target is the se_call and its body keeps retail's `beqz body;
// b se_call` layout.  data_get returns the entry pointer whose u16 at +4 is the
// flag word.

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;
};

class classSAVEDATA {
};

struct ACT_DATA {
    char pad0[4];
    unsigned short m4;
};

extern unsigned char DAT_004e8080[];
extern short DAT_004be2e0;
extern classSAVEDATA DAT_00551c00;

extern "C" ACT_DATA *data_get__12classACT_ATRFUcUcUc(void *, unsigned char,
                                                      unsigned char,
                                                      unsigned char);
extern "C" unsigned short get_scene_no__13classSAVEDATAFUs(classSAVEDATA *,
                                                           unsigned short);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

void area021_prog(classAREA *p, int a1)
{
    if (a1 != 0) {
        return;
    }
    p->m3b = 1;
    switch (DAT_004be2e0) {
    case 0:
        {
            ACT_DATA *t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 5, 1,
                                                          255);
            if (t != 0) {
                t->m4 |= 2;
            }
            t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 2, 0, 1);
            if (t != 0) {
                t->m4 &= ~2;
            }
            if (get_scene_no__13classSAVEDATAFUs(&DAT_00551c00, 32) > 0) {
                t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 3, 0, 0);
                if (t != 0) {
                    t->m4 &= ~2;
                }
                t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 9, 0, 0);
                if (t != 0) {
                    t->m4 |= 2;
                }
            } else {
                t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 3, 0, 0);
                if (t != 0) {
                    t->m4 |= 2;
                }
                t = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 9, 0, 0);
                if (t != 0) {
                    t->m4 &= ~2;
                }
            }
        }
        break;
    }
    se_call__FUiUiPfUiScUc(0x200c00, 528, 0, 0, 0, 0);
}
