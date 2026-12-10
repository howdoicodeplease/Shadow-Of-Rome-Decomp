#ifndef RECOVERED_C_ADJ_SCR_RAD_SET_CPP
#define RECOVERED_C_ADJ_SCR_RAD_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_adj_scr.cpp: rad_set at 0x1583b0, 40 bytes, linkage rad_set__12classADJ_SCRFfi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 16) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classADJ_SCR,
// resolved through its base-class chain.

void classADJ_SCR::rad_set(float p0, int p1)
{
    ADJ_SCR_FORM_WORK* pForm_work = &mpForm_work[p1];
    if ((mpForm_work != 0)) {
        pForm_work->rad = p0;
    }
}

#endif
