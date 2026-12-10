// area119_prog  0x3ea5c0  (184 bytes)  from area119.cpp
// area119_prog.  A zero update runs area119_init.  Otherwise it switches on the
// short at 0x4be2e0: case 0 sets a local unsigned short s to 1 (through a
// single-case switch, because retail re-tests the value inside the case), calls
// set_scene_no(0x551c00, 0x4be2e8, s), stores s back to 0x4be2e0 and then calls
// set(0x4f0830, 20, 255, 0); case 1 runs area119_check_sub.
//
// The inner `switch (DAT_004be2e0) { case 0: s = 1; break; }` is what produces
// retail's branch-to-body layout.  Storing DAT_004be2e0 = s *before* the set
// call lets MWCC place the sh in the jal delay slot; writing it after the call
// makes the scheduler put the store in the following branch delay instead.

class classAREA {
};

class classSAVEDATA {
};

extern unsigned char DAT_004f0830[];
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern classSAVEDATA DAT_00551c00;

extern "C" void area119_init__FP9classAREA(classAREA *);
extern "C" void set_scene_no__13classSAVEDATAFUsUs(classSAVEDATA *,
                                                   unsigned short,
                                                   unsigned short);
extern "C" void set__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                          unsigned int);
extern "C" void area119_check_sub__FP9classAREA(classAREA *);

void area119_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        area119_init__FP9classAREA(pArea);
        return;
    }
    switch (DAT_004be2e0) {
    case 0:
        {
            unsigned short s;
            switch (DAT_004be2e0) {
            case 0:
                s = 1;
                break;
            }
            set_scene_no__13classSAVEDATAFUsUs(&DAT_00551c00, DAT_004be2e8,
                                               s);
            DAT_004be2e0 = s;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 20, 255, 0);
        }
        break;
    case 1:
        area119_check_sub__FP9classAREA(pArea);
        break;
    }
}
