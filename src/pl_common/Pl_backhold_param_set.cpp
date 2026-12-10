#ifndef RECOVERED_PL_COMMON_PL_BACKHOLD_PARAM_SET_CPP
#define RECOVERED_PL_COMMON_PL_BACKHOLD_PARAM_SET_CPP

#include "include/recovered_types.h"

// Recovered from pl_common.cpp: Pl_backhold_param_set at 0x159d80, 20 bytes, linkage Pl_backhold_param_set__FP11classPLAYER, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 1740; sw 20) ending in jr ra.
// Member names come from the DWARF record for classPLAYER,
// resolved through its base-class chain.

void Pl_backhold_param_set(classPLAYER* p0)
{
    p0->mAttack_ctrl_flag = 0;
    *(unsigned int*)&p0->mRno0 = ((unsigned int)(p0->mRno0) + 2816);
}

#endif
