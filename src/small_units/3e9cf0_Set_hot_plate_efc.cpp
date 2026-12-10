// Set_hot_plate_efc  0x3e9cf0  (96 B)  from the control/effect units
// void *Set_hot_plate_efc(classCTRL *ctrl): call EFC_SYS_COMMON at 0x4e7490 with 0x40000220015, then efc2200_hot_plate_init(e,ctrl) when non-null, returning e.  The assignment-in-condition form is required for retail branch-delay scheduling.
// Verified byte-exact.

#include "include/recovered_types.h"

extern unsigned char DAT_004e7490;
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);
extern "C" void efc2200_hot_plate_init__10classEFC22FP9classCTRL(void *, classCTRL *);

void *Set_hot_plate_efc(classCTRL *ctrl)
{
    void *e;
    if ((e = call__19classEFC_SYS_COMMONFUl((void *)&DAT_004e7490, 0x40000220015UL)) != 0) {
        efc2200_hot_plate_init__10classEFC22FP9classCTRL(e, ctrl);
    }
    return e;
}
