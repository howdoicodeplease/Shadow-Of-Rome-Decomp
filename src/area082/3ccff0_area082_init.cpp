// Recovered from area082.cpp: area082_init at 0x3ccff0, 440 bytes.
// sibling clone of area119_init; m3b before Pl_anteroom_init, torch SE call

#ifndef RECOVERED_AREA082_INIT_CPP
#define RECOVERED_AREA082_INIT_CPP

// Sibling clone of area119_init (0x3ea410) onto area082_init (0x3ccff0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from area119.cpp: area082_init at 0x3ea410, 432 bytes.
// area082_init

#ifndef RECOVERED_AREA119_INIT_CPP
#define RECOVERED_AREA119_INIT_CPP

// area082_init at 0x3ea410, 432 bytes (area119.cpp). Sets up area 119 (an anteroom):
// runs the common anteroom setup, then by entry number advances the story
// stage (resetting the stage's flags), clears the event flag and starts
// the ambient sound once.

#include "include/vu0.h"

class classAREA {
public:
    unsigned char m0;              // +0x00
    unsigned char m1;              // +0x01
    unsigned char _pad_2[0x3b - 2];
    unsigned char m3b;             // +0x3b
};

extern short DAT_004be2e0;
extern unsigned int DAT_00552230;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_00507ec6;
extern unsigned char DAT_00507ec8;

extern "C" void Pl_anteroom_init(classAREA *);
void Torch_SE_Controler_082(int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START()     if (!DAT_00507ec6) {         se_call(0x80c00, 2080, 0, 0, 0, 0);         Torch_SE_Controler_082(torch);         DAT_00507ec6 = 1;     }

#define STAGE_SET(stage, sub) \
    if (DAT_00552505 < (stage)) { \
        DAT_00552504 = (sub); \
        DAT_00552505 = (stage); \
        DAT_00552234 &= ~0x100000; \
        DAT_00552234 &= ~0x200000; \
        DAT_00552234 &= ~0x400000; \
        DAT_00552234 &= ~0x800000; \
        DAT_00552234 &= ~0x1000000; \
        DAT_00552234 &= ~0x2000000; \
    } else if (DAT_00552505 == (stage) && DAT_00552504 < (sub)) { \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x2000000; \
    }

static inline void STAGE_SET_B(unsigned char stage, unsigned char sub)
{
    if (DAT_00552505 < stage) {
        DAT_00552505 = stage;
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == stage && DAT_00552504 < sub) {
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x2000000;
    }
}

void area082_init(classAREA * pArea, int torch)
{
    pArea->m3b = 1;
    Pl_anteroom_init(pArea);
    switch (DAT_004be2e0) {
    case 0:
        STAGE_SET(68, 2)
    case 1:
        DAT_00507ec8 = 0;
    case 2:
        SE_START()
        break;
    }
}

#endif

#endif
