// Recovered from salvo_check_opt.cpp: Salvo_check_trg2a at 0x3b4bb0, 1568 bytes.
// fable2 clean C

// Recovered from salvo_check_opt.cpp: Salvo_check_trg2a at 0x3b4bb0, 1568 bytes.
// Salvo checks for a kill by the player: the standard damage checks, the
// bird-kill salvo, then a salvo chosen by what did the damage. Damage not
// from a weapon opens the bare-hands salvos; a weapon opens the salvo of its
// type. The "open and set the character" step is a macro: with a literal
// null character it leaves retail's dead null test of the work.

#ifndef RECOVERED_SALVO_CHECK_TRG2A_CPP
#define RECOVERED_SALVO_CHECK_TRG2A_CPP

class classCHARACTER;
class classSAVEDATA;
class classMOTION_SPLINE;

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

class classWORK_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;           // +0x1
    unsigned char mType;           // +0x2
    unsigned char _pad_3[0x4e8 - 3];
    unsigned long mAttr;           // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *m21c;      // +0x21c
    unsigned char _pad_220[0x620 - 0x220];
    signed char m620;              // +0x620
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char m2;              // +0x2
    unsigned char _pad_3[0x460 - 3];
    unsigned long m460;            // +0x460
    unsigned char _pad_468[0x474 - 0x468];
    classWORK_CORE *m474;          // +0x474
    unsigned char _pad_478[0x673 - 0x478];
    signed char m673;              // +0x673
    unsigned char _pad_674[0x731 - 0x674];
    signed char m731;              // +0x731
    unsigned char _pad_732[0x74f - 0x732];
    signed char m74f;              // +0x74f
    unsigned char _pad_750[0x77e - 0x750];
    unsigned char m77e;            // +0x77e
    unsigned char _pad_77f[0x7c8 - 0x77f];
    signed char m7c8;              // +0x7c8
};

extern classSALVO_CHECK DAT_0055fd00;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551410;
extern unsigned short DAT_004be2e8;

extern "C" int Pr_atck_by_pl_check(classEMNPC_CORE *, unsigned long, int);
extern "C" void standard_damage_salvo_check(classSALVO_CHECK *, classPLAYER *, classEMNPC_CORE *);
extern "C" unsigned int bird_kill_counter_up(classSALVO_CHECK *);
extern "C" void gain_career(classSAVEDATA *, int, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);

#define OPEN(no, p) DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p))
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }

int Salvo_check_trg2a(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    classWORK_CORE *pAtk;

    if (Pr_atck_by_pl_check(pEm, 0x2000000000UL, 0)) {
        standard_damage_salvo_check(pSalvo, pPl, pEm);
        if (pEm->m2 == 67) {
            if (bird_kill_counter_up(pSalvo) == 10 && DAT_004be2e8 == 263) {
                SOPEN(175, PNULL)
            }
        }
        pAtk = pEm->m474;
        if (pAtk != 0) {
        if (pAtk->mKind != 4) {
            switch (pEm->m673) {
            case 4:
                break;
            case 8:
                if (pEm->m7c8 == 1) {
                    SOPEN(161, PNULL)
                    pEm->m7c8 = 2;
                    return 0;
                }
                break;
            default:
                SOPEN(128, PNULL)
                if (pEm->m731 == 0 && pEm->m77e < 2) {
                    SOPEN(42, PNULL)
                }
                return 0;
            }
        } else {
        if (pEm->m74f == 16 && pPl->m620 == 14) {
            gain_career(&DAT_00551c00, 31, 1);
        }
        switch (pAtk->mType) {
        case 0:
            if ((pEm->m460 & 0x0008000000000000UL) != 0 || pPl->m620 == 41) {
                SOPEN(129, PNULL)
            }
            break;
        case 1:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(130, PNULL)
            }
            break;
        case 2:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(131, PNULL)
            }
            break;
        case 3:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(132, PNULL)
            }
            break;
        case 4:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(133, PNULL)
            }
            break;
        case 5:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(134, PNULL)
            }
            break;
        case 10:
            if (pPl->m620 == 14 || pPl->m620 == 41) {
                SOPEN(135, PNULL)
            }
            break;
        case 45:
            if ((pEm->m460 & 0x0008000000000000UL) != 0 || pPl->m620 == 41) {
                SOPEN(136, PNULL)
            }
            break;
        case 212:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(137, PNULL)
            }
            break;
        case 213:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(138, PNULL)
            }
            break;
        case 214:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(139, PNULL)
            }
            break;
        case 215:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(140, PNULL)
            }
            break;
        case 216:
            if ((pEm->m460 & 0x0008000000000000UL) != 0) {
                SOPEN(141, PNULL)
            }
            break;
        case 226:
            if (pPl->m620 == 14 || pPl->m620 == 41) {
                SOPEN(142, PNULL)
            }
            break;
        case 23:
            if (pPl->m620 == 14) {
                if (motion_no_get(pPl->m21c, 0) == 53) {
                    SOPEN(146, PNULL)
                }
            }
            break;
        default:
            if ((pAtk->mAttr & 0x0400000000000000UL) != 0 && DAT_00551410 == 0) {
                SOPEN(147, PNULL)
                return 0;
            }
            break;
        }
        }
        }
    }
    return 0;
}

#endif
