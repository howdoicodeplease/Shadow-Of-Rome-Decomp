// Salvo_check25  0x3b51d0  (280 B)  from salvo_check.cpp
// Work state 0 requires player mCondition bit 33; then motion numbers
// 0x78/0x7c/0x79/0x7b advance Rno0 to 1.  State 1 returns 1 when the bit is
// clear.  The common tail returns 3 when the target mCondition2 bit 0 is
// set, else 3/0 from the player mCondition2 bit 0.  The switch case labels
// are listed in reverse (0x7b,0x79,0x7c,0x78): MWCC emits compares in the
// reverse of the label order, which reproduces retail ascending order.
// Verified byte-exact.

#include "include/recovered_types.h"
extern classPLAYER *DAT_004e6e60;
extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);

int Salvo_check25(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pl = DAT_004e6e60;
    classCHARACTER *t = pWork->pTarget;
    switch (pWork->Rno0) {
    case 0:
        if ((t->mCondition & 0x200000000ULL) == 0)
            return 3;
        {
            int no = motion_no_get(pl->mpMotion_spline, 0) & 0xff;
            switch (no) {
            case 0x7b:
            case 0x79:
            case 0x7c:
            case 0x78:
                pWork->Rno0 = 1;
            }
        }
        break;
    case 1:
        if ((t->mCondition & 0x200000000ULL) == 0)
            return 1;
        break;
    }
    if (t->mCondition2 & 1)
        return 3;
    return (pl->mCondition2 & 1) ? 3 : 0;
}
