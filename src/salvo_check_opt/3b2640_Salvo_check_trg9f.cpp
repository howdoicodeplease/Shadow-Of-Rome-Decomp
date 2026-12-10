// Recovered from salvo_check_opt.cpp: Salvo_check_trg9f at 0x3b2640, 692 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK_TRG9F_CPP
#define RECOVERED_SALVO_CHECK_TRG9F_CPP

class classCHARACTER;

struct OM_KIND {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
};

struct OM_HOLD {
    unsigned char m0;
    unsigned char m1;
    unsigned char _pad_2[0x386];
    OM_KIND *m388;          // +0x388
};

class classOM {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char mId;      // +0x2
    unsigned char _pad_3[0x2d];
    unsigned long m30;      // +0x30
    unsigned char _pad_38[0x428];
    unsigned long m460;     // +0x460
    unsigned char _pad_468[0x10];
    OM_HOLD *m478;          // +0x478
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x815];
    unsigned char m815;     // +0x815
};

extern unsigned char DAT_0055fd00[];

struct SALVO_CHECK_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};

extern "C" SALVO_CHECK_WORK *salvo_check_work_open(void *, int, classCHARACTER *);

#define OPEN(no, p) salvo_check_work_open(DAT_0055fd00, no, (classCHARACTER *)(p))
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w = OPEN(no, p); WSET(w, p) }
extern "C" unsigned int om30_break_counter_up(classSALVO_CHECK *);
extern "C" int Pr_atck_om_by_pl_check(classOM *, unsigned long);
extern "C" classOM *Pr_throw_atck_om_by_pl_check(classOM *, unsigned long);

int Salvo_check_trg9f(classSALVO_CHECK *pSalvo, int no, classOM *pOm)
{
    int flag;
    SALVO_CHECK_WORK *w;

    switch (pOm->mId) {
    case 3:
        if (pOm->m30 & 0x2000000000UL) {
            SOPEN(48, PNULL)
        }
        break;
    case 48:
        if (pOm->m30 & 0x2000000000UL) {
            if (om30_break_counter_up(pSalvo) >= 8) {
                salvo_check_work_open(DAT_0055fd00, 191, 0);
            }
            if (pOm->m460 & 0x2000000000000UL) {
                salvo_check_work_open(DAT_0055fd00, 186, 0);
            }
            if (pOm->m460 & 0x4000000000000UL) {
                SOPEN(187, PNULL)
            }
        }
        break;
    case 73:
        if (Pr_atck_om_by_pl_check(pOm, 0x2000000000UL) || Pr_throw_atck_om_by_pl_check(pOm, 0x2000000000UL)) {
            SOPEN(159, PNULL)
        }
        break;
    case 57:
        flag = 0;
        if (pOm->m30 & 0x2000000001UL) {
            OM_HOLD *pH = pOm->m478;
            if (pH && pH->m1 == 4 && pH->m388->m1 == 8 && pH->m388->m2 == 2) {
                w = OPEN(172, PNULL);
                WSET(w, PNULL)
                if (w && (pOm->m30 & 0x2000000000UL)) {
                    flag = 1;
                }
            }
            if (Pr_atck_om_by_pl_check(pOm, 0x2000000000UL) || Pr_throw_atck_om_by_pl_check(pOm, 0x2000000000UL)) {
                flag = 1;
            }
            if (flag) {
                if (salvo_check_work_open(DAT_0055fd00, 229, 0)) {
                    if (pSalvo->m815 == 6) {
                        salvo_check_work_open(DAT_0055fd00, 230, 0);
                    }
                }
            }
        }
        break;
    }
    return 0;
}

#endif
