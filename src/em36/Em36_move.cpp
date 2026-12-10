#ifndef RECOVERED_EM36_EM36_MOVE_CPP
#define RECOVERED_EM36_EM36_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from em36.cpp: Em36_move at 0x333070, 24 bytes, linkage Em36_move__FP15classEMNPC_CORE, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 48) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void Em36_move(classEMNPC_CORE* p0)
{
    p0->mCondition2 |= ((unsigned long)16 << 32);
}

#endif
