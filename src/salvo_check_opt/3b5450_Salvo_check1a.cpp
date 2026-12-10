// Salvo_check1a  0x3b5450  (216 bytes)  from salvo_check_opt.cpp
// Salvo_check1a.  With a player weapon in the +0x51c slot, runs
// fashion_salvo_check_core(+0x544, +0x51c, +0x520), opens salvo work 7 and,
// when the salvo byte at +0x74a is 4, work 98, returning 1.  When +0x51c is
// null and the player's +0x20 qword has bit 22 clear the same open/return-1
// sequence runs; with bit 22 set the function returns 0.
//
// The three weapons must be locals declared pWep_h, pWep_l, pWep_r: MWCC sinks
// the last-declared load (pWep_r) into the beqz delay slot, which is what
// retail does; pWep_h/pWep_r/pWep_l order sinks pWep_l instead (2 words off).
// The success/zero blocks are duplicated in the source (both open-7 sites)
// and each open-7 call is followed by a dead WSET null test.

class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

class classSALVO_CHECK {
public:
    char pad74a[0x74a];
    unsigned char m74a;
};

class classWEAPON {
};

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long long m20;
    char pad51c[0x51c - 0x28];
    classWEAPON *m51c;
    classWEAPON *m520;
    char pad544[0x544 - 0x524];
    classWEAPON *m544;
};

class SALVO_CHECK_WORK {
};

extern unsigned char DAT_0055fd00[];
extern classPLAYER *DAT_004e6e60;

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" void
fashion_salvo_check_core__FP11classWEAPONP11classWEAPONP11classWEAPON(
    classWEAPON *, classWEAPON *, classWEAPON *);

int Salvo_check1a(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pPl = DAT_004e6e60;
    classWEAPON *pWep_h = pPl->m51c;
    classWEAPON *pWep_l = pPl->m544;
    classWEAPON *pWep_r = pPl->m520;
    if (pWep_h != 0) {
        fashion_salvo_check_core__FP11classWEAPONP11classWEAPONP11classWEAPON(
            pWep_l, pWep_h, pWep_r);
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 7, 0);
            WSET(w_, PNULL)
        }
        if (pSalvo->m74a == 4) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 98, 0);
        }
        return 1;
    }
    if ((pPl->m20 & 0x400000ULL) == 0) {
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 7, 0);
            WSET(w_, PNULL)
        }
        if (pSalvo->m74a == 4) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 98, 0);
        }
        return 1;
    } else {
        return 0;
    }
}
