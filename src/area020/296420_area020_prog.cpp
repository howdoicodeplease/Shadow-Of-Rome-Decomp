// Recovered from area020.cpp: area020_prog at 0x296420, 2252 bytes.
// area020_prog: area 020 script

// area020_prog at 0x296420, 2252 bytes (template: area043_prog).
// Area 020 script. Starting the area sets the two door actions and the
// story step for the game step and starts the area sound; each frame it
// runs the area's scenario.

#ifndef RECOVERED_AREA020_PROG_CPP
#define RECOVERED_AREA020_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR;
class classAREA;

struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
    unsigned char mSub;            // +0x2d4
    unsigned char mStep;           // +0x2d5
};

extern "C" {
ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void scenario_move(void);
}

extern classACT_ATR DAT_004e8080;
extern short DAT_004be2e0;
extern SCENARIO_WORK DAT_00552230;
#define DAT_00552234 (*(volatile unsigned int *)&DAT_00552230.mFlag[1])
#define DAT_00552240 DAT_00552230.mFlag[4]
#define DAT_00552504 DAT_00552230.mSub
#define DAT_00552505 DAT_00552230.mStep

#define STEP_SET(step, sub)     if (DAT_00552505 < (step)) {         DAT_00552505 = (step);         DAT_00552504 = (sub);         DAT_00552234 &= ~0x100000;         DAT_00552234 &= ~0x200000;         DAT_00552234 &= ~0x400000;         DAT_00552234 &= ~0x800000;         DAT_00552234 &= ~0x1000000;         DAT_00552234 &= ~0x2000000;     } else if (DAT_00552505 == (step) && DAT_00552504 < (sub)) {         DAT_00552504 = (sub);         DAT_00552234 &= ~0x2000000;     }

void area020_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *ptr;

    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 1:
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 2)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 1)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(19, 0)
            if (DAT_00552240 & 0x1000000) {
                if ((ptr = data_get(&DAT_004e8080, 5, 0, 255)) != 0) {
                    ptr->mFlag |= 2;
                }
            }
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        case 3:
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 2)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 1)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(35, 0)
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        case 6:
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 2)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 1)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(48, 0)
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        case 8:
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 2)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 1)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(54, 0)
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        case 11:
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 2)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 1)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(64, 0)
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        case 12:
            se_call(0x200c00, 512, 0, 0, 0, 0);
            break;
        }
    } else {
        scenario_move();
    }
}

#endif
