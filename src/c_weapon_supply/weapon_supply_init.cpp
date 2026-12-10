#ifndef RECOVERED_C_WEAPON_SUPPLY_WEAPON_SUPPLY_INIT_CPP
#define RECOVERED_C_WEAPON_SUPPLY_WEAPON_SUPPLY_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_weapon_supply.cpp: weapon_supply_init at 0x37de20, 52 bytes, linkage weapon_supply_init__18classWEAPON_SUPPLYFUc, return void.
//
// Retail code: 10 store(s) through the object or
// a derived base (sb 2; sb 6; sb 9; sb 8; sb 7; sw 12; sh 22; sh 20; sw 60; sh 58) ending in jr ra.
// Member names come from the DWARF record for classWEAPON_SUPPLY,
// resolved through its base-class chain.

void classWEAPON_SUPPLY::weapon_supply_init(unsigned char p0)
{
    mId = p0;
    mRno0 = 1;
    mRno3 = 0;
    mRno2 = 0;
    mRno1 = 0;
    mpWep_supply = 0;
    mSupply_list_no = 0;
    mWep_supply_no = 0;
    mpPresent_weapon = 0;
    mPresent_wep_id = -1;
}

#endif
