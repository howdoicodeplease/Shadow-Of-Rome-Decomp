#ifndef RECOVERED_C_AUDIENCE_WEAPON_REQUIRED_CHECK_CPP
#define RECOVERED_C_AUDIENCE_WEAPON_REQUIRED_CHECK_CPP

#include "include/recovered_types.h"

// Recovered from c_audience.cpp: Weapon_required_check at 0x1fabb0, 20 bytes, linkage Weapon_required_check__Fv, return unsigned char.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

unsigned char Weapon_required_check()
{
    return ((unsigned int)(*(unsigned char*)((char *)0x4FF574 + 0) ^ 2) < 1);
}

#endif
