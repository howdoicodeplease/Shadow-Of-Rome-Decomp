#ifndef RECOVERED_C_EMNPC_UNIT_UNIT_DIE_CPP
#define RECOVERED_C_EMNPC_UNIT_UNIT_DIE_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_unit.cpp: unit_die at 0x28d0a0, 28 bytes, linkage unit_die__15classEMNPC_UNITFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 48; sb 1741) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_UNIT,
// resolved through its base-class chain.

void classEMNPC_UNIT::unit_die()
{
    mCondition2 |= ((unsigned long)20 << 32);
    mEm_controller.mCtrl_env_chg_flag = 0;
}

#endif
