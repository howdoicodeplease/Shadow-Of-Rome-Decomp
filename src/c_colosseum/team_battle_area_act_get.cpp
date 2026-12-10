#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_AREA_ACT_GET_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_AREA_ACT_GET_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: team_battle_area_act_get at 0x36c6b0, 16 bytes, linkage team_battle_area_act_get__14classCOLOSSEUMFi, return int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for classCOLOSSEUM,
// resolved through its base-class chain.

int classCOLOSSEUM::team_battle_area_act_get(int p0)
{
    return *(unsigned int*)((char *)((p0 << 2) + (unsigned int)this) + 68);
}

#endif
