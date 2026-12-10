// Recovered from area015.cpp: area015_prog at 0x36a5b0, 820 bytes.
// group3 clean C

#ifndef RECOVERED_AREA015_PROG_CPP
#define RECOVERED_AREA015_PROG_CPP

// area015_prog at 0x36a5b0, 820 bytes (area015.cpp).
// Area 015: on entry, opens action point 9 and starts the area's sound;
// in scene 3 it also resets the progress flags, and in scene 7 it closes
// action point 9 again. While running, a pending jump request sends the
// player to the next area for the current scene.

class classAREA {
public:
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;             // +0x04
};

class classACT_ATR {
public:
    ACT_ATR_DATA *data_get(unsigned char type, unsigned char no, unsigned char id);
};

class classSAVEDATA {
public:
    void pl_change(unsigned char, unsigned char);
};

extern classACT_ATR DAT_004e8080;
extern classSAVEDATA DAT_00551c00;
extern short DAT_004be2e0;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_00552527;
extern volatile unsigned int DAT_00552234;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area015_prog(classAREA *pArea, int rno)
{
    ACT_ATR_DATA *pData;

    if (rno == 0) {
        pData = DAT_004e8080.data_get(9, 0, 0);
        if (pData != 0) {
            pData->mFlag |= 2;
        }
        switch (DAT_004be2e0) {
        case 0:
        case 1:
        case 4:
            se_call(0x200c00, 336, 0, 0, 0, 0);
            break;
        case 3:
            if (DAT_00552505 < 49) {
                DAT_00552504 = 0;
                DAT_00552505 = 49;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (DAT_00552505 == 49 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                DAT_00552234 &= ~0x2000000;
            }
            se_call(0x200c00, 336, 0, 0, 0, 0);
            break;
        case 7:
            pData = DAT_004e8080.data_get(9, 0, 0);
            if (pData != 0) {
                pData->mFlag &= ~2;
            }
            se_call(0x200c00, 336, 0, 0, 0, 0);
            break;
        }
    } else if (DAT_00552527 != 0) {
        DAT_00552527 = 0;
        switch (DAT_004be2e0) {
        case 0:
            pArea->area_jump_req_set(1, 0x70, 0, 4);
            DAT_00551c00.pl_change(0, 0);
            break;
        case 1:
            pArea->area_jump_req_set(1, 0x101, 0, 0);
            DAT_00551c00.pl_change(0, 0);
            break;
        case 3:
            pArea->area_jump_req_set(4, 15, 0, 255);
            DAT_00551c00.pl_change(0, 0);
            break;
        case 4:
            pArea->area_jump_req_set(1, 0x111, 0, 0);
            DAT_00551c00.pl_change(0, 0);
            break;
        }
    }
}

#endif
