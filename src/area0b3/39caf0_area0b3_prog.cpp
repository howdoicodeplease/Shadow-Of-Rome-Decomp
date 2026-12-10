// Recovered from area0b3.cpp: area0b3_prog at 0x39caf0, 376 bytes.
// big10 clean C

// area0b3_prog at 0x39caf0, 376 bytes.
// Area 0b3 per-frame program. The first frame starts the ambient sound and
// the torches. Later frames switch action points 3/1 and 5/0 by event flag
// 62, show message 730 at the exit (in the alert form while on alert) and
// run the torch sounds.

#ifndef RECOVERED_AREA0B3_PROG_CPP
#define RECOVERED_AREA0B3_PROG_CPP

class classACT_ATR;
class classAREA;

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_00552234;

extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_DATA *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0b3(int);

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

void area0b3_prog(classAREA *pArea, int init)
{
    if (init == 0) {
        se_call(0x260c00, 2864, 0, 0, 0, 0);
        Torch_SE_Controler_0b3(1);
        return;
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
    Torch_SE_Controler_0b3(init);
}

#endif
