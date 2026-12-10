// Recovered from area011.cpp: area011_prog at 0x27c840, 688 bytes.
// area011_prog; STAGE_SET(33) macro, pos set per element

#ifndef RECOVERED_AREA011_PROG_CPP
#define RECOVERED_AREA011_PROG_CPP

#include "include/vu0.h"

class classAREA {
public:
    unsigned char _pad_0[0x54];
    int m54;                        // +0x54
    void area_jump_req_set(unsigned char a, unsigned short b, unsigned char c, unsigned char d);
};

class classSAVEDATA {
public:
    void pl_change(unsigned char a, unsigned char b);
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
    unsigned char _pad_2d6[0x2e2 - 0x2d6];
    unsigned char m2e2;             // +0x2e2
    unsigned char _pad_2e3[0x2f7 - 0x2e3];
    unsigned char m2f7;             // +0x2f7
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

struct JUMP_TBL {
    unsigned char mNo;
    unsigned char _pad[3];
};

extern short DAT_004be2e0;
extern short DAT_004f5740;
extern classSAVEDATA DAT_00551c00;
extern JUMP_TBL DAT_00459760[];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_011_Small(int);
void Torch_SE_Controler_011(int);

#define STAGE_SET(n)                                \
    if (DAT_00552505 < n) {                         \
        DAT_00552504 = 0;                           \
        DAT_00552505 = n;                           \
        FLAG[1] &= ~0x100000;                       \
        FLAG[1] &= ~0x200000;                       \
        FLAG[1] &= ~0x400000;                       \
        FLAG[1] &= ~0x800000;                       \
        FLAG[1] &= ~0x1000000;                      \
        FLAG[1] &= ~0x2000000;                      \
    } else if (DAT_00552505 == n) {                 \
        if (DAT_00552504 < 0) {                     \
            DAT_00552504 = 0;                       \
            FLAG[1] &= ~0x2000000;                  \
        }                                           \
    }

void area011_prog(classAREA *pArea, int rno)
{
    sceVu0FVECTOR pos;
    unsigned char no;

    pos[0] = 0.0f;
    pos[1] = 10.0f;
    pos[2] = -170.0f;
    pos[3] = 1.0f;

    if (rno == 0) {
        Torch_SE_Controler_011_Small(rno);
        Torch_SE_Controler_011(rno);
        FLAG[0] |= 0x2000000;
        se_call(0x200c00, 272, 0, 0, 0, 0);
        se_call(0x2c0c00, 273, pos, 0, 0, 0);
        switch (DAT_004be2e0) {
        case 0:
            STAGE_SET(33)
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        }
    } else {
        se_call(0x2c0c00, 273, pos, 4, 0, 0);
        if (DAT_00552230.m2f7) {
            DAT_00552230.m2f7 = 0;
            pArea->m54 = DAT_004f5740;
            no = DAT_00552230.m2e2;
            if (no) {
                DAT_00551c00.pl_change(0, 0);
                pArea->area_jump_req_set(1, 16, 0, DAT_00459760[(unsigned char)(no - 1)].mNo);
            }
        }
        Torch_SE_Controler_011_Small(rno);
        Torch_SE_Controler_011(rno);
    }
}

#endif
