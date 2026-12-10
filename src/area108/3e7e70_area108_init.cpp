// Recovered from area108.cpp: area108_init at 0x3e7e70, 980 bytes.
// area108_init

#ifndef RECOVERED_AREA108_INIT_CPP
#define RECOVERED_AREA108_INIT_CPP

// area108_init at 0x3e7e70, 980 bytes (area108.cpp). Sets up area 108 (an
// anteroom): runs the common anteroom setup, then by entry number advances
// the story stage (resetting the stage's flags), clears the event flag, sets
// the display mask and starts the three ambient sounds once.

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
extern unsigned char DAT_004e74a5;

extern "C" void Pl_anteroom_init(classAREA *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START()     if (!DAT_00507ec6) {         se_call(0x2b0c00, 4224, 0, 0, 0, 0);         se_call(0x2c0c00, 4225, pos0, 0, 0, 0);         se_call(0x1100c00, 4226, pos1, 0, 0, 0);         DAT_00507ec6 = 1;     }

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

void area108_init(classAREA * pArea)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;

    Pl_anteroom_init(pArea);
    pos0[0] = -1000.0f;
    pos0[1] = 0.0f;
    pos0[2] = 850.0f;
    pos0[3] = 1.0f;
    pos1[0] = 950.0f;
    pos1[1] = -20.0f;
    pos1[2] = 370.0f;
    pos1[3] = 1.0f;
    switch (DAT_004be2e0) {
    case 0:
        STAGE_SET_B(39, 1);
    case 1:
        DAT_00507ec8 = 0;
    case 2:
        DAT_004e74a5 = 0;
        SE_START()
        break;
    case 3:
        STAGE_SET(41, 0)
    case 4:
        DAT_00507ec8 = 0;
    case 5:
        DAT_004e74a5 = 1;
        SE_START()
        break;
    }
}

#endif
