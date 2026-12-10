// Em04_pushed_check  0x2f31d0  (80 bytes)  from em04.cpp
// Em04_pushed_check.  Returns 1 when the pusher flag (signed byte at +0x298) or
// the low three bits of the u16 pair at +0x294/+0x296 are set, and bit 0 of the
// 64-bit condition word at +0x28 is also set.
//
// The flag test must be materialised as a boolean local (`unsigned int present =
// (flag != 0);`).  A plain comparison folds into `bnez` on the loaded byte; the
// boolean conversion is what produces retail's `lb` + `sltu v0,zero,v0` pair.

#include "include/recovered_types.h"

int Em04_pushed_check(classEMNPC_EX *pEm)
{
    unsigned int present =
        (*(signed char *)((char *)pEm + 0x298) != 0);
    if (present != 0
        || ((*(unsigned short *)((char *)pEm + 0x294)
             | *(unsigned short *)((char *)pEm + 0x296)) & 7) != 0) {
        if ((*(unsigned long *)((char *)pEm + 0x28) & 1) != 0) {
            return 1;
        }
    }
    return 0;
}
