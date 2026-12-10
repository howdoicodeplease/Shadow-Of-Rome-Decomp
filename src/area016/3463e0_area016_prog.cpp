// Recovered from area016.cpp: area016_prog at 0x3463e0, 1016 bytes.
// area016_prog

#ifndef RECOVERED_AREA016_PROG_CPP
#define RECOVERED_AREA016_PROG_CPP

#include "include/vu0.h"

class classAREA;

struct MD_PARTS_WORK {
    unsigned char _pad_0[4];
    unsigned int mAttr;            // +0x04
    unsigned char _pad_8[0x180 - 8];
};

extern int area016_clip_off_tbl[5];
extern int DAT_0046f9c0[28];
extern short DAT_004be2e0;
extern MD_PARTS_WORK * DAT_004c464c;
extern unsigned short DAT_00552b30;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern volatile unsigned int DAT_00552234;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area016_prog(classAREA * pArea, int rno)
{
    sceVu0FVECTOR pos = {1871.0f, 0.0f, -386.0f, 1.0f};
    MD_PARTS_WORK * pParts;
    int i;

    switch (rno) {
    case 0:
        switch (DAT_004be2e0) {
        case 0:
        case 2:
            se_call(0x90c00, 352, pos, 0, 0, 0);
            break;
        }
        break;
    case 1:
        switch (DAT_004be2e0) {
        case 0:
        case 2:
            se_call(0x90c00, 352, pos, 4, 0, 0);
            break;
        }
        break;
    }
    if (rno == 0) {
        se_call(0x200c00, 352, 0, 0, 0, 0);
        pParts = DAT_004c464c;
        for (i = 0; i < 5; i++) {
            pParts[area016_clip_off_tbl[i]].mAttr |= 0x100000;
        }
        for (i = 0; i < 28; i++) {
            pParts[DAT_0046f9c0[i]].mAttr |= 0x200000;
        }
        if (DAT_00552b30 >= 490) {
            if (DAT_00552505 < 65) {
                DAT_00552504 = 0;
                DAT_00552505 = 65;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (DAT_00552505 == 65 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                DAT_00552234 &= ~0x2000000;
            }
        }
    }
}

#endif
