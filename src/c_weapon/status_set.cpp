#ifndef RECOVERED_C_WEAPON_STATUS_SET_CPP
#define RECOVERED_C_WEAPON_STATUS_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_weapon.cpp: status_set at 0x1a3db0, 32 bytes, linkage status_set__11classWEAPONFi, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 919; sb 21) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classWEAPON,
// resolved through its base-class chain.

void classWEAPON::status_set(int p0)
{
    if ((mParent_jnt_status != p0)) {
        mParent_jnt_status = p0;
        mRno1 = 0;
    }
}

#endif
