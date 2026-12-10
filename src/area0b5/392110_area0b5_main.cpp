// Recovered from area0b5.cpp: area0b5_main at 0x392110, 1716 bytes.
// area 0b5 per-frame script by entry point

// area0b5_main at 0x392110, 1716 bytes.
// Area 0b5 per-frame script by entry point: opens the exit door actions,
// shows the locked-door message, and on the escape entries waits for the
// event flag before it starts the area jump.

#ifndef RECOVERED_AREA0B5_MAIN_CPP
#define RECOVERED_AREA0B5_MAIN_CPP

class classACT_ATR;
class classMESSAGE;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classAREA {
public:
    unsigned char mRno;             // +0x0
    unsigned char mRno1;            // +0x1
};

struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
    unsigned char mSub;            // +0x2d4
    unsigned char mStep;           // +0x2d5
    unsigned char _pad_2d6[0x2f6 - 0x2d6];
    unsigned char m2f6;            // +0x2f6
};

extern "C" {
ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char,
                             unsigned char);
ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
int queue(classMESSAGE *, short, unsigned char, unsigned int);
int set(classMESSAGE *, short, unsigned char, unsigned int);
void secall_clear(unsigned char);
void Torch_SE_Controler_0b5(int);
}

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern SCENARIO_WORK DAT_00552230;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;

#define DOOR_OPEN(no) \
    if ((pAa = data_get(&DAT_004e8080, 5, (no), 255)) != 0) { \
        pAa->mFlag |= 2; \
    }
#define DOOR_CLOSE(no) \
    if ((pAa = data_get(&DAT_004e8080, 5, (no), 255)) != 0) { \
        pAa->mFlag &= ~2; \
    }

// Escape wait: once the event flag is up, asks for the area jump.
static inline int escape_wait(classAREA *pArea)
{
    int ret = 0;

    switch (pArea->mRno1) {
    case 0:
        pArea->mRno1++;
        break;
    case 1:
        if (DAT_00552230.m2f6) {
            pArea->mRno1++;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 3;
            DAT_004ea16c |= 0x800;
            ret = -1;
        }
        break;
    case 2:
        break;
    }
    return ret;
}

void area0b5_main(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAa;

    switch (DAT_004be2e0) {
    case 0:
        if (act_atr_check(&DAT_004e8080, 0, 5, 6, 255) != 0) {
            DAT_004ea16c |= 0x8000;
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 2:
        if (DAT_00552230.mFlag[2] & 1) {
            DOOR_OPEN(0);
            DOOR_CLOSE(5);
        } else {
            DOOR_CLOSE(0);
            DOOR_OPEN(5);
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 5, 255) != 0) {
            queue(&DAT_004f0830, 730, DAT_0055140f ? 3 : 0, 0);
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
            DOOR_OPEN(0);
            DOOR_CLOSE(1);
            DAT_004ea16c |= 0x8000;
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 4:
        if (!escape_wait(pArea)) {
            if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255) != 0) {
                DOOR_OPEN(2);
                DAT_004ea16c |= 0x8000;
            }
        }
        if (pArea->mRno) {
            pArea->mRno--;
            if (pArea->mRno == 0) {
                set(&DAT_004f0830, 10, 255, 0);
            }
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 6:
        if (!escape_wait(pArea)) {
            if (act_atr_check(&DAT_004e8080, 0, 5, 3, 255) != 0) {
                DOOR_OPEN(3);
                DAT_004ea16c |= 0x8000;
                secall_clear(5);
            }
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 8:
        if (!escape_wait(pArea)) {
            if (act_atr_check(&DAT_004e8080, 0, 5, 4, 255) != 0) {
                DOOR_OPEN(4);
                DAT_004ea16c |= 0x8000;
                secall_clear(5);
            }
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 10:
        if (!escape_wait(pArea)) {
            if (act_atr_check(&DAT_004e8080, 0, 5, 1, 255) != 0) {
                DOOR_OPEN(1);
                DAT_004ea16c |= 0x8000;
            }
        }
        Torch_SE_Controler_0b5(rno);
        break;
    case 5:
    case 13:
        Torch_SE_Controler_0b5(rno);
        break;
    case 1:
    case 3:
    case 7:
    case 9:
    case 11:
    case 12:
        break;
    }
}

#endif
