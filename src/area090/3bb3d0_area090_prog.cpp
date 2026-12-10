// Recovered from area090.cpp: area090_prog at 0x3bb3d0, 516 bytes.
// big10 clean C

// Recovered from area090.cpp: area090_prog at 0x3bb3d0. On entry, in the
// first pass of the stage, it starts the area's ambient sounds; once the
// stage timer passes 430 it moves the scenario to step 59 and clears flags
// 20-25 (or only flag 25 when already at step 59 with the sub-step's top
// bit set). Later calls restart the positioned ambient sound.

#ifndef RECOVERED_AREA090_PROG_CPP
#define RECOVERED_AREA090_PROG_CPP

#include "include/vu0.h"

class classAREA;

extern short DAT_004be2e0;
extern unsigned short DAT_00552b30;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned int DAT_00552230[];

static inline void event_flag_off(int no)
{
    DAT_00552230[no >> 5] &= ~(1 << (no & 31));
}

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area090_prog(classAREA *pArea, int rno)
{
    sceVu0FVECTOR se_pos;

    se_pos[0] = 1897.0f;
    se_pos[1] = -192.0f;
    se_pos[2] = -2933.0f;
    se_pos[3] = 1.0f;

    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 1:
            se_call(0x30c00, 2305, se_pos, 0, 0, 0);
            se_call(0x250c00, 2304, 0, 0, 0, 0);
            if (DAT_00552b30 >= 431) {
                if (DAT_00552505 < 59) {
                    DAT_00552504 = 0;
                    DAT_00552505 = 59;
                    event_flag_off(52);
                    event_flag_off(53);
                    event_flag_off(54);
                    event_flag_off(55);
                    event_flag_off(56);
                    event_flag_off(57);
                } else if (DAT_00552505 == 59 && DAT_00552504 < 0) {
                    // retail keeps the always-false unsigned < 0 test (lbu + bgez).
                    DAT_00552504 = 0;
                    event_flag_off(57);
                }
            }
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
            se_call(0x30c00, 2305, se_pos, 4, 0, 0);
            break;
        }
    }
}

#endif
