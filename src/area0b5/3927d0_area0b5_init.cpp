// Recovered from area0b5.cpp: area0b5_init at 0x3927d0, 1556 bytes.
// area 0b5 start-up by entry point

// area0b5_init at 0x3927d0, 1556 bytes.
// Area 0b5 start-up by entry point. Sets which of the two door actions
// (5/0 and 5/1) are open, starts the ambient sound, moves the story step to
// 51 when coming in through entries 2 and 4, and starts the torch sounds.

#ifndef RECOVERED_AREA0B5_INIT_CPP
#define RECOVERED_AREA0B5_INIT_CPP

class classACT_ATR;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classAREA {
public:
    unsigned char mRno;             // +0x0
};

struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
    unsigned char mSub;            // +0x2d4
    unsigned char mStep;           // +0x2d5
    unsigned char _pad_2d6[0x2f6 - 0x2d6];
    unsigned char m2f6;            // +0x2f6
};

extern "C" {
ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0b5(int);
}

extern classACT_ATR DAT_004e8080;
extern short DAT_004be2e0;
extern SCENARIO_WORK DAT_00552230;
extern unsigned char DAT_00507ec7;
#define DAT_00552234 (*(volatile unsigned int *)&DAT_00552230.mFlag[1])
#define DAT_00552504 DAT_00552230.mSub
#define DAT_00552505 DAT_00552230.mStep

#define STEP_SET(step, sub) \
    if (DAT_00552505 < (step)) { \
        DAT_00552505 = (step); \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x100000; \
        DAT_00552234 &= ~0x200000; \
        DAT_00552234 &= ~0x400000; \
        DAT_00552234 &= ~0x800000; \
        DAT_00552234 &= ~0x1000000; \
        DAT_00552234 &= ~0x2000000; \
    } else if (DAT_00552505 == (step) && DAT_00552504 < (sub)) { \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x2000000; \
    }

#define DOOR_OPEN(no) \
    if ((pAa = data_get(&DAT_004e8080, 5, (no), 255)) != 0) { \
        pAa->mFlag |= 2; \
    }
#define DOOR_CLOSE(no) \
    if ((pAa = data_get(&DAT_004e8080, 5, (no), 255)) != 0) { \
        pAa->mFlag &= ~2; \
    }

void area0b5_init(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAa;

    switch (DAT_004be2e0) {
    case 0:
        se_call(0x260c00, 2896, 0, 0, 0, 0);
        Torch_SE_Controler_0b5(rno);
        break;
    case 2:
        se_call(0x260c00, 2896, 0, 0, 0, 0);
        DOOR_CLOSE(0);
        DOOR_OPEN(1);
        STEP_SET(51, 0);
        Torch_SE_Controler_0b5(rno);
        break;
    case 4:
        se_call(0x260c00, 2896, 0, 0, 0, 0);
        DOOR_OPEN(0);
        DOOR_CLOSE(1);
        if (DAT_00552505 == 51) {
            DAT_00552234 |= 0x100000;
        }
        STEP_SET(51, 1);
        Torch_SE_Controler_0b5(rno);
        DAT_00507ec7 = 1;
        pArea->mRno = 45;
        break;
    case 6:
    case 8:
    case 10:
        DOOR_OPEN(0);
        DOOR_CLOSE(1);
        Torch_SE_Controler_0b5(rno);
        break;
    case 13:
        DOOR_OPEN(0);
        DOOR_OPEN(1);
        se_call(0x260c00, 2896, 0, 0, 0, 0);
        Torch_SE_Controler_0b5(rno);
        break;
    case 5:
    case 7:
    case 9:
        DAT_00552230.m2f6 = 0;
        DOOR_OPEN(0);
        DOOR_OPEN(1);
        if (DAT_00507ec7 == 0) {
            se_call(0x260c00, 2896, 0, 0, 0, 0);
            DAT_00507ec7 = 1;
        }
        break;
    default:
        DOOR_OPEN(0);
        DOOR_OPEN(1);
        break;
    }
}

#endif
