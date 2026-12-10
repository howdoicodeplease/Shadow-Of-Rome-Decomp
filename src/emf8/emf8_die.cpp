#ifndef RECOVERED_EMF8_EMF8_DIE_CPP
#define RECOVERED_EMF8_EMF8_DIE_CPP

#include "include/recovered_types.h"

// Recovered from emf8.cpp: emf8_die at 0x3c9c40, 24 bytes, linkage emf8_die__FP15classEMNPC_CORE, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 48) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void emf8_die(classEMNPC_CORE* p0)
{
    p0->mCondition2 |= ((unsigned long)4 << 32);
}

#endif
