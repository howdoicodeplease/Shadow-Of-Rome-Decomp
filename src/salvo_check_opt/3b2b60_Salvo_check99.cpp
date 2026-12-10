// Salvo_check99  0x3b2b60  (264 B)  from salvo_check.cpp
// SALVO_CHECK_WORK state machine: Rno0 0 clears timer0 and advances; when
// player mCondition2 bit 55 is set, timer0 increments and reaching 2 returns
// 3.  Bit 0 of mCondition2 also returns 3, as do motion numbers 0x82/0x6b;
// otherwise, if mCondition bit 0x200000 is clear, open work 7 at 0x55fd00
// and return 1, else return 0.  The explicit nop after the call matches
// retail scheduling (same idiom as Salvo_check9e).  Verified byte-exact.

class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

#include "include/recovered_types.h"
extern classPLAYER *DAT_004e6e60;
extern unsigned char DAT_0055fd00;
extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void *salvo_check_work_open(classSALVO_CHECK *, int, classCHARACTER *);

int Salvo_check99(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pl = DAT_004e6e60;
    if (pWork->Rno0 == 0) {
        pWork->timer0 = 0;
        ++pWork->Rno0;
    }
    if (pl->mCondition2 & 0x0080000000000000ULL) {
        ++pWork->timer0;
        if (pWork->timer0 > 1)
            return 3;
    }
    if (pl->mCondition2 & 1)
        return 3;
    int no = motion_no_get(pl->mpMotion_spline, 0) & 0xff;
    switch (no) {
    case 0x82:
    case 0x6b:
        return 3;
    }
    if ((pl->mCondition & 0x200000) == 0) {
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open((classSALVO_CHECK *)&DAT_0055fd00, 7, 0);
            WSET(w_, PNULL)
        }
        return 1;
    }
    return 0;
}
