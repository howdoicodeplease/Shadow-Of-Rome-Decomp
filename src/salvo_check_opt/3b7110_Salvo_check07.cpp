// Recovered from salvo_check_opt.cpp: Salvo_check07 at 0x3b7110, 608 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK07_CPP
#define RECOVERED_SALVO_CHECK07_CPP

// Salvo_check07 at 0x3b7110, 608 bytes (salvo_check_opt.cpp).
// Step 0 loads the chain timer and moves to step 1. Step 1 counts the timer
// down and ends (3) when it runs out or the chain count is 0. When the
// player newly gets condition bit 25 (or has it outside a replay), it gains
// career item 24, opens salvo 110 for the 29-kill total in a replay, then
// checks the held weapon: weapon 32 opens salvo 79, the listed weapons open
// salvo 28 outside a replay. Returns 3 when a salvo opened, else 2.

class classCHARACTER;

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x714];
    short mChain_num;              // +0x714
    unsigned char _pad_716[0x737 - 0x716];
    unsigned char mKill_a;         // +0x737
    unsigned char _pad_738[0x74c - 0x738];
    unsigned char mKill_b;         // +0x74c
    unsigned char _pad_74d[0x77f - 0x74d];
    unsigned char mKill_c;         // +0x77f

    short chain_timer_max_get();
    void *salvo_check_work_open(int no, classCHARACTER *pChr);
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    unsigned char _pad_3;
    short mTimer;                  // +0x4
};

struct WEAPON_WORK {
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
};

struct PLAYER_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned long mCondition_old;  // +0x28
    unsigned char _pad_30[0x51c - 0x30];
    WEAPON_WORK *mpWeapon;         // +0x51c
};

class classSAVEDATA {
public:
    void gain_career(int no, int num);
};

struct SALVO_WSET_WORK { int m0; int m4; classCHARACTER *m8; };
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
extern PLAYER_WORK *DAT_004e6e60;
extern unsigned char DAT_00551410;
extern classSAVEDATA DAT_00551c00;
extern classSALVO_CHECK DAT_0055fd00;

int Salvo_check07(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    PLAYER_WORK *pPl = DAT_004e6e60;
    unsigned long bit;

    switch (pWork->mStep) {
    case 0:
        pWork->mTimer = pSalvo->chain_timer_max_get();
        pWork->mStep++;
        break;
    case 1:
        if (--pWork->mTimer == 0 || pSalvo->mChain_num == 0) {
            return 3;
        }
        bit = pPl->mCondition & 0x2000000;
        if ((bit & ~(pPl->mCondition_old & 0x2000000)) != 0 || (DAT_00551410 == 0 && bit != 0)) {
            DAT_00551c00.gain_career(24, 1);
            if (DAT_00551410 != 0 && pSalvo->mKill_c + (pSalvo->mKill_a + pSalvo->mKill_b) == 29) {
                DAT_0055fd00.salvo_check_work_open(110, 0);
            }
            if (pPl->mpWeapon != 0) {
                switch (pPl->mpWeapon->mId) {
                case 57:
                case 61:
                case 70:
                case 152:
                case 83:
                case 86:
                case 97:
                case 102:
                case 155:
                case 165:
                case 168:
                case 171:
                case 237:
                case 244:
                case 247:
                    if (DAT_00551410 == 0 && DAT_0055fd00.salvo_check_work_open(28, 0) != 0) {
                        return 3;
                    }
                    break;
                case 32:
                    {
                        SALVO_WSET_WORK *w = (SALVO_WSET_WORK *)DAT_0055fd00.salvo_check_work_open(79, 0);
                        WSET(w, PNULL)
                        if (w != 0) {
                            return 3;
                        }
                    }
                    break;
                }
            }
            return 2;
        }
        break;
    }
    return 0;
}

#endif
