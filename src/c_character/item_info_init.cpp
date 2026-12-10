#ifndef RECOVERED_C_CHARACTER_ITEM_INFO_INIT_CPP
#define RECOVERED_C_CHARACTER_ITEM_INFO_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: item_info_init at 0x1b6730, 48 bytes, linkage item_info_init__14classCHARACTERFv, return void.
//
// Retail code: 8 store(s) through the object or
// a derived base (sb 1456; sb 1457; sb 1464; sb 1465; sb 1472; sb 1473; sb 1480; sb 1481) ending in jr ra.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

void classCHARACTER::item_info_init()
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
