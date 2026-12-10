#ifndef RECOVERED_PL_COMMON_PL_TREAD_SWITCH_PARAM_SET_CPP
#define RECOVERED_PL_COMMON_PL_TREAD_SWITCH_PARAM_SET_CPP

#include "include/recovered_types.h"

// Recovered from pl_common.cpp: Pl_tread_switch_param_set at 0x159690, 24 bytes, linkage Pl_tread_switch_param_set__FP11classPLAYERP14classOBJ_MODEL, return unsigned int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 20; sw 1156) ending in jr ra.
// Member names come from the DWARF record for classPLAYER,
// resolved through its base-class chain.

unsigned int Pl_tread_switch_param_set(classPLAYER* p0, classOBJ_MODEL* p1)
{
    *(unsigned int*)&p0->mRno0 = ((unsigned int)(p0->mRno0) + 11520);
    p0->mpHold = p1;
    return 1;
}

#endif
