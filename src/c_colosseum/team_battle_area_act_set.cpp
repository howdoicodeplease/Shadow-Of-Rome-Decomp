#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_AREA_ACT_SET_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_AREA_ACT_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: team_battle_area_act_set at 0x36c6c0, 16 bytes, linkage team_battle_area_act_set__14classCOLOSSEUMFiP14classCHARACTER, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 68) ending in jr ra.
// Member names come from the DWARF record for classCOLOSSEUM,
// resolved through its base-class chain.

void classCOLOSSEUM::team_battle_area_act_set(int p0, classCHARACTER* p1)
{
    *(unsigned int*)((char *)((p0 << 2) + (unsigned int)this) + 68) = (unsigned int)p1;
}

#endif
