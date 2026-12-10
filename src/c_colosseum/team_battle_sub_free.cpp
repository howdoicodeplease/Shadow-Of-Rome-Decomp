#ifndef RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_FREE_CPP
#define RECOVERED_C_COLOSSEUM_TEAM_BATTLE_SUB_FREE_CPP

#include "include/recovered_types.h"

// Recovered from c_colosseum.cpp: classCOLOSSEUM::team_battle_sub_free at
// 0x36c6f0, 40 bytes. Clears the team slot if it still points at pSub.

void classCOLOSSEUM::team_battle_sub_free(int team, classCHARACTER* pSub)
{
    unsigned int base = team * 4;
    base += (unsigned int)this;
    classCHARACTER** slot = (classCHARACTER**)(base + 0x34);
    if (*slot == pSub) {
        *slot = 0;
    }
}

#endif
