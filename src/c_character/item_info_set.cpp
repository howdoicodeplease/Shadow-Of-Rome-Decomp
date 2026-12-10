#ifndef RECOVERED_C_CHARACTER_ITEM_INFO_SET_CPP
#define RECOVERED_C_CHARACTER_ITEM_INFO_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: item_info_set at 0x1b6710, 24 bytes, linkage item_info_set__14classCHARACTERFii, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 1456; sh 1458) ending in jr ra.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

void classCHARACTER::item_info_set(int p0, int p1)
{
    mItem_info[p0].be_flag = 1;
    mItem_info[p0].item_id = p1;
}

#endif
