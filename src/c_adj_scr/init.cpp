#ifndef RECOVERED_C_ADJ_SCR_INIT_CPP
#define RECOVERED_C_ADJ_SCR_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_adj_scr.cpp: init at 0x154f90, 48 bytes, linkage init__17classADJ_SCR_LINEFP16classADJ_SCR_MANPv, return void.
//
// Retail code: 10 store(s) through the object or
// a derived base (sw 0; sw 8; sw 12; sb 96; sw 4; sw 36; sw 80; sw 84; sw 88; sw 92) ending in jr ra.
// Member names come from the DWARF record for classADJ_SCR_LINE,
// resolved through its base-class chain.

void classADJ_SCR_LINE::init(classADJ_SCR_MAN* p0, void* p1)
{
    mpManager = p0;
    mpPoint0 = 0;
    mpPoint1 = 0;
    mPoint_type = 2;
    mpParent = p1;
    mpBreak_parent = 0;
    mOffset[0] = 0;
    mOffset[1] = 0;
    mOffset[2] = 0;
    mOffset[3] = 0;
}

#endif
