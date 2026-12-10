#ifndef RECOVERED_C_WEAPON_WEAPON_QUIT_CPP
#define RECOVERED_C_WEAPON_WEAPON_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_weapon.cpp: weapon_quit at 0x1a5ef0, 12 bytes, linkage weapon_quit__11classWEAPONFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 20) ending in jr ra.
// Member names come from the DWARF record for classWEAPON,
// resolved through its base-class chain.

void classWEAPON::weapon_quit()
{
    *(unsigned int*)&mRno0 = 2;
}

#endif
