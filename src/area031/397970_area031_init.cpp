// Recovered from area031.cpp: area031_init at 0x397970, 1936 bytes.
// area031_init

#ifndef RECOVERED_AREA031_INIT_CPP
#define RECOVERED_AREA031_INIT_CPP

// area031_init at 0x397970, 1936 bytes (area031.cpp). Sets up area 031 (an
// anteroom): runs the common anteroom setup and raises the area's active
// flag, then by entry number advances the story stage (resetting the stage's
// flags), clears the event flag and starts the ambient sound once. An unknown
// entry drops the active flag again.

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
extern int DAT_005558d0;

extern "C" void Pl_anteroom_init(classAREA *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START()     if (!DAT_00507ec6) {         se_call(0x340c00, 785, 0, 0, 0, 0);         DAT_00507ec6 = 1;     }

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

void area031_init(classAREA * pArea)
{
    pArea->m3b = 1;
    Pl_anteroom_init(pArea);
    pArea->m1 = 0;
    pArea->m0 = 0;
    DAT_005558d0 = 1;
    switch (DAT_004be2e0) {
    case 1:
        SE_START()
        break;
    case 2:
        STAGE_SET(50, 0)
    case 3:
        DAT_00507ec8 = 0;
    case 4:
        SE_START()
        break;
    case 5:
        STAGE_SET(50, 1)
    case 6:
        DAT_00507ec8 = 0;
    case 7:
        SE_START()
        break;
    case 8:
        STAGE_SET(52, 0)
    case 9:
        DAT_00507ec8 = 0;
    case 10:
        SE_START()
        break;
    case 11:
        STAGE_SET_B(52, 2);
    case 12:
        DAT_00507ec8 = 0;
    case 13:
        SE_START()
        break;
    case 14:
        STAGE_SET_B(52, 2);
    case 15:
        DAT_00507ec8 = 0;
    case 16:
        SE_START()
        break;
    default:
        DAT_005558d0 = 0;
        break;
    }
}

#endif
