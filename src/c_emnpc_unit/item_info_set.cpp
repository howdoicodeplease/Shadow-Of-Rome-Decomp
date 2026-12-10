#ifndef RECOVERED_C_EMNPC_UNIT_ITEM_INFO_SET_CPP
#define RECOVERED_C_EMNPC_UNIT_ITEM_INFO_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_unit.cpp: item_info_set at 0x28bdd0, 24 bytes, linkage item_info_set__15classEMNPC_UNITFii, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 3268; sh 3270) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_UNIT,
// resolved through its base-class chain.

void classEMNPC_UNIT::item_info_set(int p0, int p1)
{
    mItem_info[p0].be_flag = 1;
    mItem_info[p0].item_id = p1;
}

#endif
