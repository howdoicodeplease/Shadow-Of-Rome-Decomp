// Recovered from salvo_check_opt.cpp: Salvo_check_trg02 at 0x3b7ae0, 1580 bytes.
// fable2 clean C

// Recovered from salvo_check_opt.cpp: Salvo_check_trg02 at 0x3b7ae0, 1580 bytes.
// Salvo checks when an NPC is damaged: the dismember salvos while it is
// already dying, then for a hit from the player's weapon the standard damage
// checks, the per-NPC and per-weapon salvos and the throw-hit salvos; a hit
// from a thrown object of kind 8/2 opens salvo 47.

#ifndef RECOVERED_SALVO_CHECK_TRG02_CPP
#define RECOVERED_SALVO_CHECK_TRG02_CPP

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x750];
    unsigned char m750;            // +0x750
    unsigned char _pad_751[0x763 - 0x751];
    unsigned char m763;            // +0x763
    unsigned char m764;            // +0x764
    class SALVO_CHECK_WORK *salvo_check_work_open(int, class classCHARACTER *);
};

class classPLAYER;

class classWORK_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;           // +0x1
    unsigned char mType;           // +0x2
    unsigned char _pad_3[0x388 - 3];
    classWORK_CORE *mpOwner;       // +0x388
    unsigned char _pad_38c[0x4e8 - 0x38c];
    unsigned long mAttr;           // +0x4e8
    unsigned char _pad_4f0[0x51a - 0x4f0];
    signed char m51a;              // +0x51a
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
    unsigned char _pad_40[0x450 - 0x40];
    unsigned char m450;            // +0x450
    unsigned char _pad_451[0x478 - 0x451];
    classWORK_CORE *mpDamage_work; // +0x478
    unsigned char _pad_47c[4];
    int m480;                      // +0x480
    unsigned char _pad_484[0x77c - 0x484];
    signed char m77c;              // +0x77c
    signed char m77d;              // +0x77d
};

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classCHARACTER *m8;
};

extern classSALVO_CHECK DAT_0055fd00;
extern unsigned char DAT_00551410;
extern unsigned short DAT_004be2e8;

extern "C" void
standard_damage_salvo_check__FP16classSALVO_CHECKP11classPLAYERP15classEMNPC_CORE(
    classSALVO_CHECK *, classPLAYER *, classEMNPC_CORE *);
extern "C" unsigned int bird_kill_counter_up__16classSALVO_CHECKFv(classSALVO_CHECK *);
extern "C" unsigned int throw_hit_counter_up__16classSALVO_CHECKFv(classSALVO_CHECK *);

#define OPEN(no, p) DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p))

#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }

int Salvo_check_trg02(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    classWORK_CORE *pAtk;
    int flag;
    SALVO_CHECK_WORK *w;
    classWORK_CORE *pOwner;

    flag = 0;
    if (pEm->m450 < 4 && pEm->m77c == 0 && (pEm->m30 & 0x2000000001UL) != 0) {
        if ((pEm->m20 & 0x20000000) != 0) {
            if ((pEm->m20 & 0x100000000UL) != 0) {
                return 0;
            }
            if (pEm->m480 != 0) {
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
                        OPEN(101, 0);
                    }
                }
            }
            return 0;
        }
        pAtk = pEm->mpDamage_work;
        if (pAtk != 0 && pAtk->mKind == 4 && (pOwner = pAtk->mpOwner) != 0) {
            if (pOwner == (classWORK_CORE *)pPl) {
                standard_damage_salvo_check__FP16classSALVO_CHECKP11classPLAYERP15classEMNPC_CORE(
                    pSalvo, pPl, pEm);
                if (pAtk->m51a != 0) {
                    SOPEN(75, (classCHARACTER *)pEm)
                }
                if (pEm->m77d != 0) {
                    SOPEN(44, (classCHARACTER *)pEm)
                } else if ((pEm->m30 & 0x2000000000UL) != 0) {
                    flag = 1;
                }
                if ((pEm->m20 & 0x20000000000UL) != 0) {
                    OPEN(35, 0);
                }
                if ((pAtk->mAttr & 0x0400000000000000UL) != 0 && DAT_00551410 == 0) {
                    w = OPEN(32, PNULL);
                    WSET(w, PNULL)
                    if (w != 0 && pSalvo->m750 == 29) {
                        OPEN(109, 0);
                    }
                }
                switch (pEm->m2) {
                case 64:
                case 75:
                case 66:
                case 77:
                    SOPEN(174, PNULL)
                    break;
                case 67:
                    SOPEN(231, PNULL)
                    if ((pEm->m30 & 0x2000000000UL) != 0) {
                        if (bird_kill_counter_up__16classSALVO_CHECKFv(pSalvo) == 10 && DAT_004be2e8 == 263) {
                            SOPEN(175, PNULL)
                        }
                    }
                    break;
                case 46:
                    if ((pEm->m38 & 0x0001000000000000UL) != 0) {
                        SOPEN(184, PNULL)
                    }
                    break;
                case 34:
                    if ((pEm->m38 & 0x0001000000000000UL) != 0) {
                        SOPEN(177, PNULL)
                    }
                    break;
                case 35:
                case 250:
                    if ((pEm->m38 & 0x0002000000000000UL) != 0) {
                        OPEN(242, 0);
                    }
                    if ((pEm->m38 & 0x0004000000000000UL) != 0) {
                        OPEN(244, 0);
                    }
                    break;
                }
                switch (pAtk->mType) {
                case 9:
                    SOPEN(2, (classCHARACTER *)pEm)
                    return 0;
                case 11:
                case 13:
                    if (flag != 0 && DAT_00551410 != 0) {
                        w = OPEN(144, pEm);
                        WSET(w, (classCHARACTER *)pEm)
                        if (w != 0) {
                            return 0;
                        }
                    }
                    SOPEN(54, (classCHARACTER *)pEm)
                    return 0;
                }
                if (throw_hit_counter_up__16classSALVO_CHECKFv(pSalvo) == 10) {
                    OPEN(104, 0);
                }
                if (flag != 0) {
                    if ((pAtk->mAttr & 0x0400000000000000UL) != 0 && DAT_00551410 == 0) {
                        SOPEN(147, PNULL)
                    } else {
                        SOPEN(148, PNULL)
                    }
                }
            } else if (pOwner->mKind == 8 && pOwner->mType == 2) {
                SOPEN(47, (classCHARACTER *)pEm)
                return 0;
            }
        }
    }
    return 0;
}

#endif
