#ifndef RECOVERED_EMF4_EMF4_DIE_CPP
#define RECOVERED_EMF4_EMF4_DIE_CPP

#include "include/recovered_types.h"

// Recovered from emf4.cpp: emf4_die at 0x39e2e0, 24 bytes, linkage emf4_die__FP13classEMNPC_EX, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 48) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

void emf4_die(classEMNPC_EX* p0)
{
    p0->mCondition2 |= ((unsigned long)4 << 32);
}

#endif
