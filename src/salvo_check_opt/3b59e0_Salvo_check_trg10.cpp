// Recovered from salvo_check_opt.cpp: Salvo_check_trg10 at 0x3b59e0, 1884 bytes.
// fable2 clean C

// Recovered from salvo_check_opt.cpp: Salvo_check_trg10 at 0x3b59e0, 1884 bytes.
// Salvo checks for a dismember or fracture kill by the player. The first
// switch counts the lost parts (or broken bones) for the "several at once"
// salvos, the second opens the salvo of the single part. The "open and set
// the character" step is a macro: with a literal null character it leaves
// retail's dead null test of the work.

#ifndef RECOVERED_SALVO_CHECK_TRG10_CPP
#define RECOVERED_SALVO_CHECK_TRG10_CPP

class classCHARACTER;
class classPLAYER;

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

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x6e8];
    unsigned int m6e8;             // +0x6e8
    unsigned int m6ec;             // +0x6ec
    unsigned char _pad_6f0[0x75e - 0x6f0];
    signed char m75e;              // +0x75e
};

extern classSALVO_CHECK DAT_0055fd00;

extern "C" int Pr_atck_by_pl_check(classEMNPC_CORE *, unsigned long, int);
extern "C" unsigned int chop_counter_up(classSALVO_CHECK *);
extern "C" int fracture_check(classEMNPC_CORE *, int);
extern "C" unsigned int fracture_counter_up(classSALVO_CHECK *);

#define OPEN(no, p) DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p))
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }

int Salvo_check_trg10(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    int cnt;
    int i;
    SALVO_CHECK_WORK *w;

    cnt = 0;
    if (Pr_atck_by_pl_check(pEm, 0x4000000000UL, 0)) {
        if (pEm->m75e == 0) {
            SOPEN(95, (classCHARACTER *)pEm)
        }
        switch (pEm->m75e) {
        case 0:
        case 1:
        case 2:
        case 5:
            for (i = 0; i < 5; i++) {
                if ((pEm->m6e8 & (1 << i)) == 0) {
                    cnt++;
                }
            }
            if (cnt == 2) {
                w = OPEN(38, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (pEm->m75e != 4) {
                        if (chop_counter_up(pSalvo) == 10) {
                            SOPEN(105, PNULL)
                        }
                    } else {
                        SOPEN(19, (classCHARACTER *)pEm)
                    }
                    return 0;
                }
            }
            if (cnt >= 3) {
                w = OPEN(39, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (pEm->m75e != 4) {
                        if (chop_counter_up(pSalvo) == 10) {
                            SOPEN(105, PNULL)
                        }
                    } else {
                        SOPEN(19, (classCHARACTER *)pEm)
                    }
                    return 0;
                }
            }
            break;
        case 3:
            for (i = 0; i < 5; i++) {
                if ((pEm->m6ec & (1 << i)) == 0) {
                    cnt++;
                }
            }
            if (cnt == 1) {
                w = OPEN(38, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (chop_counter_up(pSalvo) == 10) {
                        SOPEN(105, PNULL)
                    }
                    return 0;
                }
            }
            if (cnt == 2) {
                w = OPEN(39, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (chop_counter_up(pSalvo) == 10) {
                        SOPEN(105, PNULL)
                    }
                    return 0;
                }
            }
            if (cnt >= 3) {
                w = OPEN(150, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (chop_counter_up(pSalvo) == 10) {
                        SOPEN(105, PNULL)
                    }
                    return 0;
                }
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            for (i = 0; i < 8; i++) {
                if (fracture_check(pEm, i)) {
                    cnt++;
                }
            }
            if (cnt == 2) {
                w = OPEN(40, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (fracture_counter_up(pSalvo) == 10) {
                        SOPEN(106, PNULL)
                    }
                    return 0;
                }
            }
            if (cnt >= 3) {
                w = OPEN(41, pEm);
                WSET(w, (classCHARACTER *)pEm)
                if (w != 0) {
                    if (fracture_counter_up(pSalvo) == 10) {
                        SOPEN(106, PNULL)
                    }
                    return 0;
                }
            }
            break;
        }
        switch (pEm->m75e) {
        case 0:
            w = OPEN(16, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (chop_counter_up(pSalvo) == 10) {
                    SOPEN(105, PNULL)
                }
                return 0;
            }
            break;
        case 1:
        case 2:
            w = OPEN(17, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (chop_counter_up(pSalvo) == 10) {
                    SOPEN(105, PNULL)
                }
                return 0;
            }
            break;
        case 3:
            w = OPEN(18, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (chop_counter_up(pSalvo) == 10) {
                    SOPEN(105, PNULL)
                }
                return 0;
            }
            break;
        case 4:
            SOPEN(19, (classCHARACTER *)pEm)
            return 0;
        case 6:
        case 7:
            w = OPEN(21, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (fracture_counter_up(pSalvo) == 10) {
                    SOPEN(106, PNULL)
                }
                return 0;
            }
            break;
        case 8:
        case 9:
            w = OPEN(22, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (fracture_counter_up(pSalvo) == 10) {
                    SOPEN(106, PNULL)
                }
                return 0;
            }
            break;
        case 10:
            w = OPEN(20, pEm);
            WSET(w, (classCHARACTER *)pEm)
            if (w != 0) {
                if (fracture_counter_up(pSalvo) == 10) {
                    SOPEN(106, PNULL)
                }
                return 0;
            }
            break;
        }
    }
    return 0;
}

#endif
