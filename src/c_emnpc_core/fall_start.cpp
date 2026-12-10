#ifndef RECOVERED_C_EMNPC_CORE_FALL_START_CPP
#define RECOVERED_C_EMNPC_CORE_FALL_START_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: fall_start at 0x248f30, 64 bytes, linkage fall_start__15classEMNPC_COREFv, return int.
//
// Retail code: 6 store(s) through the object or
// a derived base (sb 21; sb 22; sb 23; sb 1822; sw 1148; sw 1152) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

int classEMNPC_CORE::fall_start()
{
    if ((mpFall_func_adr != 0)) {
        mRno1 = 6;
        mRno2 = 0;
        mRno3 = 0;
        mDie_flag = 3;
        mpPl_damage_work = 0;
        mpPl_throw_damage_work = 0;
        return 1;
    }
    else {
        return 0;
    }
}

#endif
