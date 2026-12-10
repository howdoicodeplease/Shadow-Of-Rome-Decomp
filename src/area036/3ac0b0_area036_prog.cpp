// area036_prog  0x3ac0b0  (148 bytes)  from area036.cpp
// area036_prog.  A zero argument runs area036_init.  Otherwise, when the short
// at 0x4be2e0 is 1, it moves the COLOSSEUM object at 0x55f830 and, if bit 4 of
// the word at 0x552548 is set, clears that bit and raises bit 0x8000 of the
// global flag word at 0x4ea16c.
//
// The 0x4be2e0 guard must be a single-case switch: that produces retail's
// `beq -> body; b end; body:` layout, while an `if` inverts it to one `bne`.

class classAREA {
};

extern unsigned char DAT_0055f830[];
extern short DAT_004be2e0;
extern unsigned int DAT_00552548;
extern unsigned int DAT_004ea16c;

extern "C" void area036_init__FP9classAREA(classAREA *);
extern "C" void move__14classCOLOSSEUMFi(void *, int);

void area036_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        area036_init__FP9classAREA(p);
        return;
    }
    switch (DAT_004be2e0) {
    case 1:
        move__14classCOLOSSEUMFi(DAT_0055f830, 0);
        {
            unsigned int f = DAT_00552548;
            if ((f & 0x10) != 0) {
                DAT_00552548 = f & ~0x10;
                DAT_004ea16c |= 0x8000;
            }
        }
        break;
    }
}
