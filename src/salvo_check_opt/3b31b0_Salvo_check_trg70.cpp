// Recovered from salvo_check_opt.cpp: Salvo_check_trg70 at 0x3b31b0, 492 bytes.
// small clean C

// Salvo_check_trg70 at 0x3b31b0, 492 bytes. Recovered from salvo_check_opt.cpp.
// The 151 opens keep retail's dead null test of the returned work only
// because of the never-taken pWork->pChara store (an inlined "open and set
// the character" step with a null character); an empty if is removed.

#ifndef RECOVERED_SALVO_CHECK_TRG70_CPP
#define RECOVERED_SALVO_CHECK_TRG70_CPP

class classCHARACTER;

class classWEAPON {
public:
    char pad0[0x551];
    signed char m551;
};

class SALVO_CHECK_WORK {
public:
    char pad0[8];
    classCHARACTER *pChara;
};

class classSALVO_CHECK {
public:
    char pad0[0x711];
    signed char m711;
    SALVO_CHECK_WORK *salvo_check_work_open(int, classCHARACTER *);
};

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long m20;
    unsigned long m28;
    unsigned long m30;
    char pad38[0x51c - 0x38];
    classWEAPON *m51c;
    classWEAPON *m520;
    char pad524[0x544 - 0x524];
    classWEAPON *m544;
};

extern classSALVO_CHECK DAT_0055fd00;
extern unsigned char DAT_00551410;

void fashion_salvo_check_core(classWEAPON *, classWEAPON *, classWEAPON *);

void Salvo_check_trg70(classSALVO_CHECK *pSalvo, classPLAYER *pPl)
{
    classWEAPON *pWep_h = pPl->m544;
    classWEAPON *pWep_r = pPl->m51c;
    classWEAPON *pWep_l = pPl->m520;
    int flag;

    if ((pPl->m20 & 0x2000000000000UL) || (pPl->m28 & 0x2000000000000UL) ||
        !pSalvo->m711) {
        flag = 0;
        if (pWep_r && pWep_r->m551 == 3) {
            pWep_r->m551 = 0;
            flag = 1;
        }
        if (pWep_l && pWep_l->m551 == 3) {
            pWep_l->m551 = 0;
            flag = 1;
        }
        if (DAT_00551410 && pWep_h && pWep_h->m551 == 4) {
            pWep_h->m551 = 0;
            flag = 2;
        }
        if (!DAT_00551410) {
            if (flag) {
                SALVO_CHECK_WORK *pWork = DAT_0055fd00.salvo_check_work_open(151, 0);
                if (pWork) {
                    if ((classCHARACTER *)0) {
                        pWork->pChara = 0;
                    }
                }
            }
        } else {
            switch (flag) {
            case 1: {
                SALVO_CHECK_WORK *pWork = DAT_0055fd00.salvo_check_work_open(151, 0);
                if (pWork) {
                    if ((classCHARACTER *)0) {
                        pWork->pChara = 0;
                    }
                }
                break;
            }
            case 2:
                DAT_0055fd00.salvo_check_work_open(111, 0);
                break;
            }
        }
        fashion_salvo_check_core(pWep_h, pWep_r, pWep_l);
    } else {
        if (pPl->m20 & 0x800000000UL) {
            fashion_salvo_check_core(pWep_h, pWep_r, pWep_l);
        }
        if (pPl->m30 & 0x10000000000UL) {
            fashion_salvo_check_core(0, pWep_r, pWep_l);
        }
    }
}

#endif
