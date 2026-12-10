#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_SET_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: team_battle_sub_set at 0x36c720, 16 bytes, linkage team_battle_sub_set__14classCOLOSSEUMFiP14classCHARACTER, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 52) ending in jr ra.
// Member names come from the DWARF record for classCOLOSSEUM,
// resolved through its base-class chain.

void classCOLOSSEUM::team_battle_sub_set(int p0, classCHARACTER* p1)
{
    *(unsigned int*)((char *)((p0 << 2) + (unsigned int)this) + 52) = (unsigned int)p1;
}

#endif
