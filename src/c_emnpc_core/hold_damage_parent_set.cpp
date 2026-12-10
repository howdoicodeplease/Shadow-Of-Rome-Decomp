#ifndef RECOVERED_C_EMNPC_CORE_HOLD_DAMAGE_PARENT_SET_CPP
#define RECOVERED_C_EMNPC_CORE_HOLD_DAMAGE_PARENT_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: hold_damage_parent_set at 0x24ce60, 48 bytes, linkage hold_damage_parent_set__15classEMNPC_COREFP14classCHARACTERi, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sw 1140; sw 1144; sw 1140; sw 1148; sb 1998) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

void classEMNPC_CORE::hold_damage_parent_set(classCHARACTER* p0, int p1)
{
    mpDamage_work = (void*)p0;
    mpDamage_parent = (void*)p0;
    if ((p1 != -1)) {
        mpDamage_work = (void*)p0->mpWeapon[p1];
    }
    mpPl_damage_work = (classOBJ_MODEL*)p0;
    mAttack_char_group = p0->mChar_group;
}

#endif
