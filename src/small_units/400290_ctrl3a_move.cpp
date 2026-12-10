// ctrl3a_move  0x400290  (88 B)  from the control/effect units
// void ctrl3a_move(classCTRL *c): Colosseum_Ext_Cockpit(mFree0, mTimer0, mFree[0], 0), then --mTimer0; when it reaches 0, ctrl_free(c).
// Verified byte-exact.

#include "include/recovered_types.h"

extern unsigned char DAT_004e7490;
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);
extern "C" void efc2200_hot_plate_init__10classEFC22FP9classCTRL(void *, classCTRL *);
extern "C" unsigned int Colosseum_Ext_Cockpit(unsigned char, unsigned int,
                                              unsigned int, unsigned int);
extern "C" void ctrl_free(classCTRL *);

void ctrl3a_move(classCTRL *c)
{
    Colosseum_Ext_Cockpit(c->mFree0, c->mTimer0, c->mFree[0], 0);
    if (--c->mTimer0 <= 0)
        ctrl_free(c);
}
