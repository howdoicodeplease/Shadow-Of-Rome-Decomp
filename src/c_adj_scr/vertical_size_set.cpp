#ifndef RECOVERED_C_ADJ_SCR_VERTICAL_SIZE_SET_CPP
#define RECOVERED_C_ADJ_SCR_VERTICAL_SIZE_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_adj_scr.cpp: vertical_size_set at 0x1578f0, 40 bytes, linkage vertical_size_set__21classADJ_SCR_CYLINDERFffi, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 20; sw 24) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classADJ_SCR_CYLINDER,
// resolved through its base-class chain.

void classADJ_SCR_CYLINDER::vertical_size_set(float p0, float p1, int p2)
{
    ADJ_SCR_FORM_WORK* pForm_work = &mpForm_work[p2];
    if ((mpForm_work != 0)) {
        pForm_work->upper_size = p0;
        pForm_work->lower_size = p1;
    }
}

#endif
