// Recovered from area080.cpp: area080_init at 0x3ca4e0, 824 bytes.
// area082_init recipe, two stage blocks

// Recovered from area080.cpp: area080_init at 0x3ca4e0, 824 bytes.
// area082_init's recipe twice over: entries 0-2 raise the story stage to
// 66/2 and entries 3-5 to 66/3, each falling through to the event-flag
// clear and the one-time ambient sound.

#ifndef RECOVERED_AREA080_INIT_CPP
#define RECOVERED_AREA080_INIT_CPP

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
void Torch_SE_Controler_080(int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START()     if (!DAT_00507ec6) {         se_call(0x80c00, 2048, 0, 0, 0, 0);         Torch_SE_Controler_080(torch);         DAT_00507ec6 = 1;     }

#define STAGE_SET(stage, sub) \
    if (DAT_00552505 < (stage)) { \
        DAT_00552505 = (stage); \
        DAT_00552504 = (sub); \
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

void area080_init(classAREA * pArea, int torch)
{
    pArea->m3b = 1;
    Pl_anteroom_init(pArea);
    switch (DAT_004be2e0) {
    case 0:
        STAGE_SET(66, 2)
    case 1:
        DAT_00507ec8 = 0;
    case 2:
        SE_START()
        break;
    case 3:
        STAGE_SET(66, 3)
    case 4:
        DAT_00507ec8 = 0;
    case 5:
        SE_START()
        break;
    }
}

#endif
