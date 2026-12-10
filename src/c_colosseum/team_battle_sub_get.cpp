#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_GET_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_GET_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: team_battle_sub_get at 0x36c6d0, 16 bytes, linkage team_battle_sub_get__14classCOLOSSEUMFi, return int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for classCOLOSSEUM,
// resolved through its base-class chain.

int classCOLOSSEUM::team_battle_sub_get(int p0)
{
    return *(unsigned int*)((char *)((p0 << 2) + (unsigned int)this) + 52);
}

#endif
