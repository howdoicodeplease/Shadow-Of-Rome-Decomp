// Recovered from area0b9.cpp: area0b9_prog at 0x3dfe70, 548 bytes.
// big10 clean C

// area0b9_prog at 0x3dfe70, 548 bytes.
// Area 0b9 per-frame program. The first frame opens action point 3/3
// before play time 450 (5/2 after) and starts the ambient sound. Later
// frames show message 725 at point 5/2 before time 450, switch points 3/1
// and 5/0 by event flag 62 and show message 730 at the exit.

#ifndef RECOVERED_AREA0B9_PROG_CPP
#define RECOVERED_AREA0B9_PROG_CPP

class classACT_ATR;
class classAREA;

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
    int queue(short, unsigned char, unsigned int);
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned short DAT_00552b30;
extern unsigned int DAT_00552234;

extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_DATA *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static inline void atr_on(unsigned char a, unsigned char b)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, 255);
    if (pAtr) {
        pAtr->mFlag |= 2;
    }
}

static inline void atr_off(unsigned char a, unsigned char b)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, 255);
    if (pAtr) {
        pAtr->mFlag &= ~2;
    }
}

void area0b9_prog(classAREA *pArea, int init)
{
    if (init == 0) {
        if (DAT_00552b30 < 450) {
            atr_on(3, 3);
        } else {
            atr_on(5, 2);
        }
        se_call(0x200c00, 2960, 0, 0, 0, 0);
        return;
    }
    if (DAT_00552b30 < 450 && act_atr_check(&DAT_004e8080, 1, 5, 2, 255)) {
        DAT_004f0830.set(725, DAT_0055140f ? 3 : 0, 0);
    }
    if (DAT_00552234 & 0x40000000) {
        atr_on(3, 1);
        atr_off(5, 0);
    } else {
        atr_off(3, 1);
        atr_on(5, 0);
    }
    if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
        DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
    }
}

#endif
