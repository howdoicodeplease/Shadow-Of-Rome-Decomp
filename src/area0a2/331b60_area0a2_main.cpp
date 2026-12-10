// Recovered from area0a2.cpp: area0a2_main at 0x331b60, 956 bytes.
// area0a2 main: volatile 2234/2505 local no, element-wise pos

#ifndef RECOVERED_AREA0A2_MAIN_CPP
#define RECOVERED_AREA0A2_MAIN_CPP

#include "include/vu0.h"

class classACT_ATR;
class classAREA;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;
};

extern classACT_ATR DAT_004e8080;
extern classAREA DAT_004ea0d0;
extern unsigned int DAT_004b1e58 __attribute__((section(".sdata")));
extern short DAT_004be2e0;
extern unsigned char DAT_00552512;
extern unsigned char DAT_0055251c;
extern unsigned char DAT_00552526;
extern volatile unsigned char DAT_00552505;
extern unsigned char DAT_00552504;
extern unsigned short DAT_00552b30;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern short DAT_004f573e;

extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area0a2_main(classAREA * pArea)
{
    ACT_ATR_PARAM * pAtr;
    unsigned char no;

    switch (DAT_004be2e0) {
    case 1:
        if (DAT_00552512) {
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
                pAtr->Flags |= 2;
            }
            DAT_00552234 |= 0x40000000;
            DAT_00552b30 = 235;
        }
        if (DAT_0055251c) {
            DAT_00552244 |= 2;
        } else {
            DAT_00552244 &= ~2;
        }
        break;
    case 3:
        if (DAT_00552b30 < 315 && DAT_00552526 > 0) {
            DAT_00552b30 = 315;
            if (DAT_00552505 == 48) {
                DAT_00552234 |= 0x100000;
            }
            no = DAT_00552505;
            if (no < 48) {
                DAT_00552505 = 48;
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (no == 48 && DAT_00552504 <= 0) {
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x2000000;
            }
        }
        if (DAT_00552b30 < 450) {
            sceVu0FVECTOR pos;
            pos[0] = -1100.0f;
            pos[1] = 307.0f;
            pos[2] = 1500.0f;
            pos[3] = 1.0f;
            if (DAT_004b1e58 > 3750) {
                se_call(0x1010f00, 0xff00, pos, 0, 0, 0);
                DAT_004b1e58 = 0;
            } else {
                se_call(0x1010f00, 0xff00, pos, 4, 0, 0);
            }
            DAT_004b1e58++;
        } else {
            sceVu0FVECTOR pos;
            pos[0] = -1100.0f;
            pos[1] = 307.0f;
            pos[2] = 1500.0f;
            pos[3] = 1.0f;
            if (DAT_004b1e58 > 2610) {
                se_call(0x1000f00, 0xff00, pos, 0, 0, 0);
                DAT_004b1e58 = 0;
            } else {
                se_call(0x1000f00, 0xff00, pos, 4, 0, 0);
            }
            DAT_004b1e58++;
        }
        break;
    case 4:
        break;
    }
    if (DAT_004f573e == 5) {
        area_jump_req_set(&DAT_004ea0d0, 4, 15, 0, 255);
    }
}

#endif
