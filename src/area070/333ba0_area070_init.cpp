// Recovered from area070.cpp: area070_init at 0x333ba0, 2944 bytes.
// area070_init

#ifndef RECOVERED_AREA070_INIT_CPP
#define RECOVERED_AREA070_INIT_CPP

// area070_init at 0x333ba0, 2944 bytes (area070.cpp). Sets up area 070 (the
// anteroom): runs the common anteroom setup, then by entry number queues the
// story event of that entry, advances the story stage (resetting the stage's
// flags), and starts the ambient sound once. Last it takes items 24, 27 and
// 28 from the player's stock.

#include "include/vu0.h"

class classSCENARIO;

class classAREA {
public:
    unsigned char m0;              // +0x00
    unsigned char m1;              // +0x01
    unsigned char _pad_2[0x3b - 2];
    unsigned char m3b;             // +0x3b
};

extern classSCENARIO DAT_00551c00;
extern short DAT_004be2e0;
extern unsigned short DAT_004be338;
extern unsigned int DAT_00552230;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned short DAT_0055134c;
extern unsigned char DAT_0055134e[16];
extern unsigned short DAT_0055135e[16];
extern unsigned char DAT_00507ec6;
extern unsigned char DAT_00507ec8;

extern "C" void Pl_anteroom_init(classAREA *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned char item_sub(classSCENARIO *, unsigned char, unsigned int, unsigned char);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

#define EVENT_PUSH(id)     if (DAT_0055134c < 16) {         DAT_0055134e[DAT_0055134c] = 0;         DAT_0055135e[(*(volatile unsigned short *)&DAT_0055134c)++] = (id);     }

#define SE_START() \
    if (!DAT_00507ec6) { \
        se_call(0x80c00, 1793, 0, 0, 0, 0); \
        DAT_00507ec6 = 1; \
    }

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

void area070_init(classAREA * pArea)
{
    Pl_anteroom_init(pArea);
    pArea->m3b = 1;
    pArea->m1 = 0;
    pArea->m0 = 0;
    switch (DAT_004be2e0) {
    case 2:
        EVENT_PUSH(379)
        SE_START()
        DAT_00507ec8 = 0;
        break;
    case 1:
        DAT_00552230 |= 0x2000000;
        STAGE_SET_B(0, 0);
    case 3:
        SE_START()
        break;
    case 5:
        SE_START()
        break;
    case 7:
        DAT_00552230 |= 0x2000000;
        EVENT_PUSH(378)
        SE_START()
        DAT_00507ec8 = 0;
        break;
    case 6:
        STAGE_SET(34, 0)
    case 8:
        SE_START()
        break;
    case 10:
        EVENT_PUSH(376)
        SE_START()
        DAT_00507ec8 = 0;
        break;
    case 9:
        STAGE_SET_B(34, 2);
    case 11:
        SE_START()
        break;
    case 13:
        EVENT_PUSH(374)
        SE_START()
        DAT_00507ec8 = 0;
        break;
    case 12:
        STAGE_SET(36, 1)
    case 14:
        SE_START()
        break;
    case 16:
        EVENT_PUSH(373)
        SE_START()
        DAT_00507ec8 = 0;
        break;
    case 15:
        STAGE_SET_B(36, 2);
    case 17:
        SE_START()
        break;
    }
    item_sub(&DAT_00551c00, pl_item_lv(), 24, 1);
    item_sub(&DAT_00551c00, pl_item_lv(), 27, 3);
    item_sub(&DAT_00551c00, pl_item_lv(), 28, 1);
}

#endif
