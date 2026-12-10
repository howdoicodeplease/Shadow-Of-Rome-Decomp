// Recovered from salvo_check_opt.cpp: Salvo_check_trga2 at 0x3b24b0, 400 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK_TRGA2_CPP
#define RECOVERED_SALVO_CHECK_TRGA2_CPP

class classCHARACTER;
class classPLAYER;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned long mCondition_old;  // +0x28
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x460 - 0x38];
    unsigned long m460;            // +0x460
    unsigned char _pad_468[0x74f - 0x468];
    signed char m74f;              // +0x74f
    unsigned char _pad_750[0x77c - 0x750];
    signed char m77c;              // +0x77c
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[8];
    classCHARACTER *m8;            // +0x8
    unsigned char _pad_c;
    unsigned char m0d;             // +0xd
};

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
    int into_flame_count_check();
};

class classSAVEDATA {
public:
    void gain_career(int no, int num);
};

#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no) { SALVO_CHECK_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, 0); WSET(w_, PNULL) }

extern classSALVO_CHECK DAT_0055fd00;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
int standard_damage_salvo_check(classSALVO_CHECK *pSalvo, classPLAYER *pPl, classEMNPC_CORE *pEm);

int Salvo_check_trga2(classSALVO_CHECK *pSalvo, classPLAYER *pPl, classEMNPC_CORE *pEm)
{
    unsigned long trg;
    SALVO_CHECK_WORK *w;

    if (pEm->m77c == 0) {
#define TRG(m) ((pEm->mCondition & (m)) & ~(pEm->mCondition_old & (m)))
        if (TRG(0x20000000000UL) && ((pEm->m30 & 1) || ((pEm->m30 & 0x2000000000UL) && TRG(0x20000000000UL) && pEm->m74f == 16))
            && (pEm->m460 & 0x20000000000UL)) {
            DAT_00551c00.gain_career(35, 1);
            standard_damage_salvo_check(pSalvo, pPl, pEm);
            w = DAT_0055fd00.salvo_check_work_open(15, 0);
            WSET(w, PNULL)
            if (w) {
                w->m0d = 1;
            }
            w = DAT_0055fd00.salvo_check_work_open(pSalvo->into_flame_count_check() ? 163 : 162, 0);
            WSET(w, PNULL)
            if (w) {
                if (pEm->mCondition_old & 0x1000000000000000UL) {
                    DAT_0055fd00.salvo_check_work_open(164, 0);
                }
                if (DAT_004be2e8 == 274) {
                    SOPEN(173)
                }
                return 0;
            }
        }
    }
    return 0;
}

#endif
