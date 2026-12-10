// Recovered from area012.cpp: area012_prog at 0x39a700, 1088 bytes.
// group3 clean C

#ifndef RECOVERED_AREA012_PROG_CPP
#define RECOVERED_AREA012_PROG_CPP

class classAREA;

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

extern unsigned short DAT_00552b30;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Snorer_move_012__FiUc(int, unsigned char);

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

void area012_prog(classAREA *pArea, int rno)
{
    unsigned char lv;

    if (rno == 0) {
        rno = 1;
        se_call(0x200c00, 288, 0, 0, 0, 0);
        if (DAT_00552b30 >= 436) {
            STAGE_SET(60)
        } else if (DAT_00552b30 >= 411) {
            STAGE_SET(55)
        } else if (DAT_00552b30 >= 260) {
            STAGE_SET(38)
        }
    }
    if (DAT_00552b30 < 260) {
        lv = 0;
    } else if (DAT_00552b30 < 340) {
        lv = 1;
    } else if (DAT_00552b30 < 411) {
        lv = 2;
    } else if (DAT_00552b30 < 430) {
        lv = 3;
    } else if (DAT_00552b30 < 490) {
        lv = 4;
    } else {
        lv = 5;
    }
    Snorer_move_012__FiUc(rno, lv);
}

#endif
