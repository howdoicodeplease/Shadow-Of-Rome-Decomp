// Recovered from salvo_check_opt.cpp: Salvo_check_trg01 at 0x3b83c0, 1704 bytes.
// fable2 clean C

// Recovered from salvo_check_opt.cpp: Salvo_check_trg01 at 0x3b83c0, 1704 bytes.
// Salvo checks when an NPC dies. A kill by the player runs the standard
// damage checks, the per-weapon, per-attack and per-NPC salvos; a kill while
// the NPC was already dismembered opens the dismember salvos; any other
// death with a throw source opens the "let them kill each other" salvos.
// The "open and set the character" step is a macro: with a literal null
// character it leaves retail's dead null test of the work (see PATTERNS.md).

#ifndef RECOVERED_SALVO_CHECK_TRG01_CPP
#define RECOVERED_SALVO_CHECK_TRG01_CPP

class classCHARACTER;
class classSAVEDATA;

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classCHARACTER *m8;
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x750];
    unsigned char m750;            // +0x750
    unsigned char _pad_751[0x762 - 0x751];
    unsigned char m762;            // +0x762
    unsigned char m763;            // +0x763
    unsigned char m764;            // +0x764
    SALVO_CHECK_WORK *salvo_check_work_open(int, classCHARACTER *);
};

class classWORK_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;           // +0x1
    unsigned char _pad_2[0x4e8 - 2];
    unsigned long mAttr;           // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0xb2];
    short mDir;                    // +0xb2
    unsigned char _pad_b4[0x620 - 0xb4];
    signed char m620;              // +0x620
    signed char m621;              // +0x621
    unsigned char _pad_622[0x64c - 0x622];
    signed char m64c;              // +0x64c
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char m2;              // +0x2
    unsigned char _pad_3[0x20 - 3];
    unsigned long m20;             // +0x20
    unsigned long m28;             // +0x28
    unsigned long m30;             // +0x30
    unsigned long m38;             // +0x38
    unsigned char _pad_40[0xb2 - 0x40];
    short mDir;                    // +0xb2
    unsigned char _pad_b4[0x244 - 0xb4];
    float m244;                    // +0x244
    unsigned char _pad_248[0x460 - 0x248];
    unsigned long m460;            // +0x460
    unsigned char _pad_468[0x474 - 0x468];
    classWORK_CORE *m474;          // +0x474
    unsigned char _pad_478[4];
    int m47c;                      // +0x47c
    unsigned char _pad_480[0x664 - 0x480];
    signed char m664;              // +0x664
    unsigned char _pad_665[0x753 - 0x665];
    signed char m753;              // +0x753
};

extern classSALVO_CHECK DAT_0055fd00;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551410;
extern unsigned int DAT_00552234;

extern "C" int Pr_atck_by_pl_check(classEMNPC_CORE *, unsigned long, int);
extern "C" void standard_damage_salvo_check(classSALVO_CHECK *, classPLAYER *, classEMNPC_CORE *);
extern "C" void gain_career(classSAVEDATA *, int, int);
extern "C" int lift_off_count_check(classSALVO_CHECK *);
extern "C" int Dir_diff_get(short, short);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define OPEN(no, p) DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p))
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }

int Salvo_check_trg01(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    SALVO_CHECK_WORK *w;
    classWORK_CORE *pAtk;
    int no;

    if (Pr_atck_by_pl_check(pEm, 1, 0)) {
        if ((pEm->m20 & 0x120000000UL) == 0) {
            standard_damage_salvo_check(pSalvo, pPl, pEm);
            pAtk = pEm->m474;
            if (pAtk != 0 && pAtk->mKind == 4 &&
                (pAtk->mAttr & 0x0400000000000000UL) != 0 && DAT_00551410 == 0) {
                w = OPEN(32, PNULL);
                WSET(w, PNULL)
                if (w != 0 && pSalvo->m750 == 29) {
                    OPEN(109, 0);
                }
            }
            if ((pPl->m620 == 14 && pEm->m753 != 13) ||
                (pEm->m753 == 13 && pEm->m664 == 23)) {
                if ((pEm->m30 & 0x100) != 0 && pPl->m621 == 0) {
                    SOPEN(25, PNULL)
                    DAT_00552234 |= 0x10000;
                    gain_career(&DAT_00551c00, 28, 1);
                }
                gain_career(&DAT_00551c00, 31, 1);
                OPEN(27, 0);
            }
            if (pPl->m620 == 1 && pPl->m64c == 0 && pEm->m2 != 66 && pEm->m2 != 77) {
                SOPEN(71, (classCHARACTER *)pEm)
            }
            if ((pEm->m30 & 4) != 0) {
                if (pEm->m2 == 64 || pEm->m2 == 75) {
                    SOPEN(182, PNULL)
                    return 0;
                }
                SOPEN(77, (classCHARACTER *)pEm)
                if (!(pEm->m244 < 10.0f)) {
                    switch (lift_off_count_check(pSalvo)) {
                    case 0:
                        no = 1;
                        break;
                    case 1:
                        no = 64;
                        break;
                    default:
                        no = 65;
                        break;
                    }
                    if (OPEN(no, 0) != 0) {
                        switch (pEm->m2) {
                        case 34:
                            if ((pEm->m38 & 0x0001000000000000UL) != 0) {
                                OPEN(177, 0);
                            }
                            break;
                        }
                        return 0;
                    }
                }
            }
            switch (pEm->m2) {
            case 64:
            case 75:
            case 66:
            case 77:
                SOPEN(181, PNULL)
                break;
            case 46:
                if ((pEm->m38 & 0x0002000000000000UL) != 0) {
                    SOPEN(233, PNULL)
                }
                break;
            case 34:
                if ((pEm->m38 & 0x0001000000000000UL) != 0) {
                    SOPEN(177, PNULL)
                }
                break;
            case 35:
            case 250:
                if ((pEm->m460 & 0x0001000000000000UL) != 0) {
                    if (ABS(Dir_diff_get(pPl->mDir, pEm->mDir)) < 512) {
                        OPEN(246, 0);
                    }
                }
                break;
            }
            if ((pEm->m20 & 0x20000000000UL) != 0 &&
                (pEm->m460 & 0x0020000000000000UL) == 0) {
                OPEN(35, 0);
                return 0;
            }
        } else {
            if ((pEm->m30 & 0x80000000000UL) != 0) {
                w = OPEN(52, PNULL);
                WSET(w, PNULL)
                if (w != 0 && pSalvo->m764 == 4) {
                    OPEN(99, 0);
                }
            }
            if ((pEm->m30 & 0x40000000000UL) != 0) {
                w = OPEN(51, PNULL);
                WSET(w, PNULL)
                if (w != 0 && pSalvo->m763 == 4) {
                    SOPEN(101, PNULL)
                }
            }
        }
    } else {
        if ((pEm->m30 & 0x10000) != 0 && pEm->m47c != 0 &&
            ((pEm->m30 & 0x20000000000UL) != 0 || (pEm->m30 & 0x10000000000UL) != 0)) {
            if ((pEm->m30 & 0x10000000000UL) != 0) {
                gain_career(&DAT_00551c00, 33, 1);
            }
            w = OPEN(50, PNULL);
            WSET(w, PNULL)
            if (w != 0) {
                if ((pEm->m30 & 0x10000000000UL) != 0) {
                    if (pEm->m2 == 46) {
                        OPEN(234, 0);
                    }
                    if (pEm->m2 == 48) {
                        OPEN(239, 0);
                    }
                }
                if (pSalvo->m762 == 4) {
                    OPEN(100, 0);
                }
            }
        }
    }
    return 0;
}

#endif
