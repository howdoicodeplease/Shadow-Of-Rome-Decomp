#ifndef RECOVERED_C_EMNPC_CORE_TOTAL_DAMAGE_RESET_CPP
#define RECOVERED_C_EMNPC_CORE_TOTAL_DAMAGE_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: total_damage_reset at 0x24cff0, 12 bytes, linkage total_damage_reset__15classEMNPC_COREFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sh 1830; sh 1832) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::total_damage_reset()
{
    mTotal_damage = 0;
    mTotal_damage_timer = 0;
}

#endif
