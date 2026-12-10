#ifndef RECOVERED_C_EMNPC_UNIT_ITEM_INFO_INIT_CPP
#define RECOVERED_C_EMNPC_UNIT_ITEM_INFO_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_unit.cpp: item_info_init at 0x28bdf0, 48 bytes, linkage item_info_init__15classEMNPC_UNITFv, return void.
//
// Retail code: 8 store(s) through the object or
// a derived base (sb 3268; sb 3269; sb 3276; sb 3277; sb 3284; sb 3285; sb 3292; sb 3293) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_UNIT,
// resolved through its base-class chain.

void classEMNPC_UNIT::item_info_init()
{
    mItem_info[0].be_flag = 0;
    mItem_info[0].info_id = 0;
    mItem_info[1].be_flag = 0;
    mItem_info[1].info_id = 1;
    mItem_info[2].be_flag = 0;
    mItem_info[2].info_id = 2;
    mItem_info[3].be_flag = 0;
    mItem_info[3].info_id = 3;
}

#endif
