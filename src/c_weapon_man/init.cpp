#ifndef RECOVERED_C_WEAPON_MAN_INIT_CPP
#define RECOVERED_C_WEAPON_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_weapon_man.cpp: init at 0x308980, 12 bytes, linkage init__15classWEAPON_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 4; sw 8) ending in jr ra.
// Member names come from the DWARF record for classWEAPON_MAN,
// resolved through its base-class chain.

void classWEAPON_MAN::init()
{
    mWep_break_area_num = 0;
    mpWep_break_area_adr = 0;
}

#endif
