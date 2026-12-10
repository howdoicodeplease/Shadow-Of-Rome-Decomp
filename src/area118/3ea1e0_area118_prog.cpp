// area118_prog  0x3ea1e0  (224 bytes)  from area118.cpp
// area118_prog.  A zero update runs area118_init.  Otherwise it switches on the
// short at 0x4be2e0: cases 0 and 3 select a local unsigned short s through a
// nested switch (1 for case 0, 4 for case 3), then call
// set_scene_no(0x551c00, 0x4be2e8, s), store s back to 0x4be2e0 and call
// set(0x4f0830, 20, 255, 0); cases 1 and 4 run area118_check_sub.
//
// The nested switch gives retail's branch-to-body daddiu assignments, and the
// local must be `unsigned short` (not short/int/long): that type produces the
// daddiu immediates and passes s to the unsigned-short parameter without an
// extra truncation andi.  The store before the set call fills the jal delay.

class classAREA {
};

class classSAVEDATA {
};

extern unsigned char DAT_004f0830[];
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern classSAVEDATA DAT_00551c00;

extern "C" void area118_init__FP9classAREA(classAREA *);
extern "C" void area118_check_sub__FP9classAREA(classAREA *);
extern "C" void set_scene_no__13classSAVEDATAFUsUs(classSAVEDATA *,
                                                   unsigned short,
                                                   unsigned short);
extern "C" void set__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                          unsigned int);

void area118_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        area118_init__FP9classAREA(pArea);
        return;
    }
    switch (DAT_004be2e0) {
    case 0:
    case 3:
        {
            unsigned short s;
            switch (DAT_004be2e0) {
            case 0:
                s = 1;
                break;
            case 3:
                s = 4;
                break;
            }
            set_scene_no__13classSAVEDATAFUsUs(&DAT_00551c00, DAT_004be2e8,
                                               s);
            DAT_004be2e0 = s;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 20, 255, 0);
        }
        break;
    case 1:
    case 4:
        area118_check_sub__FP9classAREA(pArea);
        break;
    }
}
