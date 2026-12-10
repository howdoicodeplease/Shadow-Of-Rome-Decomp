// Recovered from area118.cpp: area118_init at 0x3e9ed0, 776 bytes.
// area118_init

#ifndef RECOVERED_AREA118_INIT_CPP
#define RECOVERED_AREA118_INIT_CPP

// area118_init at 0x3e9ed0, 776 bytes (area118.cpp). Sets up area 118 (an
// anteroom): runs the common anteroom setup, then by entry number advances
// the story stage (resetting the stage's flags), clears the event flag and
// starts the ambient sound once.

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
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START()     if (!DAT_00507ec6) {         se_call(0x2a0c00, 4480, 0, 0, 0, 0);         DAT_00507ec6 = 1;     }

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

void area118_init(classAREA * pArea)
{
    Pl_anteroom_init(pArea);
    pArea->m3b = 1;
    switch (DAT_004be2e0) {
    case 0:
        STAGE_SET(56, 1)
    case 1:
        DAT_00507ec8 = 0;
    case 2:
        SE_START()
        break;
    case 3:
        STAGE_SET(58, 0)
    case 4:
        DAT_00507ec8 = 0;
    case 5:
        SE_START()
        break;
    }
}

#endif
