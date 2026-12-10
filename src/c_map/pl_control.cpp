#ifndef RECOVERED_C_MAP_PL_CONTROL_CPP
#define RECOVERED_C_MAP_PL_CONTROL_CPP

#include "include/recovered_types.h"

// Recovered from c_map.cpp: pl_control at 0x2fc370, 36 bytes, linkage pl_control__FP11classPLAYER, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 32; sb 48) ending in jr ra.
// Member names come from the DWARF record for classPLAYER,
// resolved through its base-class chain.

void pl_control(classPLAYER* p0)
{
    p0->mCondition = (p0->mCondition | p0->mCondition_old);
    p0->mCondition2 = (p0->mCondition2 | p0->mCondition2_old);
}

#endif
