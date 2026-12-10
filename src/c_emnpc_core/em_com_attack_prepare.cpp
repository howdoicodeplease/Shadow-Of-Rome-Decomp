#ifndef RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_PREPARE_CPP
#define RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_PREPARE_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: em_com_attack_prepare at 0x2485b0, 12 bytes, linkage em_com_attack_prepare__15classEMNPC_COREFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 1580; sw 1584) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::em_com_attack_prepare()
{
    mCom_attack_ctrl_on_c = 0;
    mCom_attack_ctrl_trg_c = 0;
}

#endif
