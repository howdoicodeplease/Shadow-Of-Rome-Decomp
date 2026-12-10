// Pl_equip_back_status_get  0x159bd0  (160 B)  from pl_common.cpp
// Builds a two-bit back-equip status from mpWeapon[0..3].  Bit 0 is set
// when weapon 0 is absent and either weapon 2 exists or m4cc > 1; bit 1
// is set when weapon 1 is absent, weapon 3 exists and the corresponding
// weapon (0 for status 0, 2 for status 1) does not have flag bit 1.
//
// The m4cc test must be written > 1: >= 2 and 2 <= m4cc make MWCC
// put the slti result in v1 instead of at (two words off).  The goto
// labels preserve retail block order.  Verified byte-exact.

#include "include/recovered_types.h"

unsigned int Pl_equip_back_status_get(classPLAYER *p)
{
    unsigned int status = 0;
    classWEAPON *w0 = p->mpWeapon[0];
    classWEAPON *w2 = p->mpWeapon[2];
    classWEAPON *w1 = p->mpWeapon[1];
    classWEAPON *w3 = p->mpWeapon[3];
    if (w0 == 0) {
        if (w2 != 0 || *(signed char *)((char *)p + 0x4cc) > 1)
            status |= 1;
    }
    if (w1 != 0)
        goto end;
    if (w3 == 0)
        goto end;
    if (status != 0)
        goto check;
    if (w0 == 0)
        goto set2;
    if ((w0->mWep_equip_flag & 2) == 0)
        goto set2;
check:
    if (status != 1)
        goto end;
    if (w2 == 0)
        goto set2;
    if (w2->mWep_equip_flag & 2)
        goto end;
set2:
    status |= 2;
end:
    return status;
}
