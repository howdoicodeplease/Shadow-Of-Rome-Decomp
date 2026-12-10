#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_STONE_AREA_SET_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_STONE_AREA_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: team_battle_stone_area_set at 0x36c6a0, 16 bytes, linkage team_battle_stone_area_set__14classCOLOSSEUMFiP25EMPLOT_INDICATE_AREA_WORK, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 60) ending in jr ra.
// Member names come from the DWARF record for classCOLOSSEUM,
// resolved through its base-class chain.

void classCOLOSSEUM::team_battle_stone_area_set(int p0, EMPLOT_INDICATE_AREA_WORK* p1)
{
    *(unsigned int*)((char *)((p0 << 2) + (unsigned int)this) + 60) = (unsigned int)p1;
}

#endif
