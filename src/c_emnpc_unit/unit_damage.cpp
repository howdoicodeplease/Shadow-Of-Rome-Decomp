#ifndef RECOVERED_C_EMNPC_UNIT_UNIT_DAMAGE_CPP
#define RECOVERED_C_EMNPC_UNIT_UNIT_DAMAGE_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_unit.cpp: unit_damage at 0x28d0c0, 8 bytes, linkage unit_damage__15classEMNPC_UNITFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1741) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_UNIT,
// resolved through its base-class chain.

void classEMNPC_UNIT::unit_damage()
{
    mEm_controller.mCtrl_env_chg_flag = 0;
}

#endif
