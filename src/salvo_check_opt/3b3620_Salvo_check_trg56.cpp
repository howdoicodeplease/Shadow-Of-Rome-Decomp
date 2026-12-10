// Recovered from salvo_check_opt.cpp: Salvo_check_trg56 at 0x3b3620, 820 bytes.
// small clean C

// Salvo_check_trg56  0x3b3620  (820 bytes)
// Salvos for the player's special finishing moves (attack type in +0x620):
// the weapon-specific throw (87 for weapon ids 213 and 2, else 86), the
// bone breaker (88 and 20, then 40 for one broken bone or 41 for several,
// with the fracture counter's salvo 106 at ten), and the moves 89, 90,
// 91, 92 (the last also 254 when the stage flag is set). Nothing while
// condition bit 35 is set.

#ifndef RECOVERED_SALVO_CHECK_TRG56_CPP
#define RECOVERED_SALVO_CHECK_TRG56_CPP

class classCHARACTER;

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classCHARACTER *m8;
};

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int, classCHARACTER *);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
};

class classEMNPC_CORE;

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x484 - 0x28];
    classEMNPC_CORE *mpCatch;      // +0x484
    unsigned char _pad_488[0x51c - 0x488];
    classWEAPON *mpWeapon;         // +0x51c
    unsigned char _pad_520[0x620 - 0x520];
    signed char mCom_attack_no;    // +0x620
};

extern classSALVO_CHECK DAT_0055fd00;
extern unsigned char DAT_00551410;

extern "C" int fracture_check(classEMNPC_CORE *, int);
extern "C" unsigned int fracture_counter_up(classSALVO_CHECK *);

#define OPEN(no, p) DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p))
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }

void Salvo_check_trg56(classSALVO_CHECK *pSalvo, classPLAYER *pPl)
{
    classWEAPON *pWep;
    classEMNPC_CORE *pEm;
    int i;
    int num;
    SALVO_CHECK_WORK *w;

    if (pPl->mCondition & 0x800000000UL)
        return;
    switch (pPl->mCom_attack_no) {
    case 22:
        pWep = pPl->mpWeapon;
        if (pWep) {
            switch (pWep->mId) {
            case 2:
            case 213:
                SOPEN(87, PNULL)
                break;
            default:
                SOPEN(86, PNULL)
                break;
            }
        }
        break;
    case 43:
        SOPEN(88, PNULL)
        w = OPEN(20, PNULL);
        WSET(w, PNULL)
        if (w != 0) {
            pEm = pPl->mpCatch;
            num = 0;
            for (i = 0; i < 8; i++) {
                if (fracture_check(pEm, i))
                    num++;
            }
            if (num == 1) {
                w = OPEN(40, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (fracture_counter_up(pSalvo) == 10) {
                        SOPEN(106, PNULL)
                    }
                }
            }
            if (num >= 2) {
                w = OPEN(41, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (fracture_counter_up(pSalvo) == 10) {
                        SOPEN(106, PNULL)
                    }
                }
            }
        }
        break;
    case 23:
        SOPEN(89, PNULL)
        break;
    case 8:
        if (pPl->mCondition & 0x10000000000UL)
            SOPEN(90, PNULL)
        break;
    case 7:
        if (pPl->mCondition & 0x10000000000UL)
            SOPEN(91, PNULL)
        break;
    case 26:
        if (pPl->mCondition & 0x10000000000UL) {
            SOPEN(92, PNULL)
            if (DAT_00551410)
                SOPEN(254, PNULL)
        }
        break;
    }
}

#endif
