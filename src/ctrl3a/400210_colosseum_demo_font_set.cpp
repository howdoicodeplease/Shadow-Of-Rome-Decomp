#ifndef RECOVERED_CTRL3A_COLOSSEUM_DEMO_FONT_SET_CPP
#define RECOVERED_CTRL3A_COLOSSEUM_DEMO_FONT_SET_CPP

// Recovered from ctrl3a.cpp: Colosseum_demo_font_set at 0x400210, 120 bytes.
// Allocates a classCTRL through the WORK_MAN at 0x4e69e0 (type 12, id 58,
// no extra arguments), then fills three fields from the arguments:
//   +0x18 (byte)  = id
//   +0x270 (short)= time
//   +0x3b0 (word) = arg0
// and returns the object (or null).
//
// The global must be passed as a symbol address, not the literal 0x4e69e0:
// MWCC then emits retail's `lui a0,0x4e; addiu a0,a0,0x69e0` instead of
// `lui v0,0x4e; ori a0,v0,0x69e0`, and the argument-zero moves schedule into
// retail's prologue slots.  The three argument temporaries stay in s2/s1/s0
// across the allocation call.

class classCTRL {
public:
    char pad0[0x18];
    unsigned char m18;
    char pad1[0x270 - 0x19];
    unsigned short m270;
    char pad2[0x3b0 - 0x272];
    int m3b0;
};

extern unsigned char DAT_004e69e0[];
extern "C" void *ext_0016f040(unsigned int, int, int, int, int);

classCTRL *Colosseum_demo_font_set(int id, int arg0, int time)
{
    classCTRL *pCtrl = (classCTRL *)ext_0016f040((unsigned int)DAT_004e69e0,
                                                 12, 58, 0, 0);
    if (pCtrl == 0)
        return 0;
    pCtrl->m18 = id;
    pCtrl->m270 = time;
    pCtrl->m3b0 = arg0;
    return pCtrl;
}

#endif
