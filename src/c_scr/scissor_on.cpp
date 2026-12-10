#ifndef RECOVERED_C_SCR_SCISSOR_ON_CPP
#define RECOVERED_C_SCR_SCISSOR_ON_CPP

#include "include/recovered_types.h"

// Recovered from c_scr.cpp: scissor_on at 0x223a30, 24 bytes, linkage scissor_on__14classMODEL_SCRFv, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sw 288; sw 292; sw 296; sw 300) ending in jr ra.
// Member names come from the DWARF record for classMODEL_SCR,
// resolved through its base-class chain.

void classMODEL_SCR::scissor_on()
{
    mpOya_model = (classMODEL_BASE*)-1;
    *(unsigned int*)&mpScale = -1;
    mParts_disp_attr = -1;
    mParts_disp_old = -1;
}

#endif
