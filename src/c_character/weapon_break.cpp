#ifndef RECOVERED_C_CHARACTER_WEAPON_BREAK_CPP
#define RECOVERED_C_CHARACTER_WEAPON_BREAK_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: weapon_break at 0x1b78f0, 32 bytes, linkage weapon_break__14classCHARACTERFi, return classWEAPON*.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 898) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

classWEAPON* classCHARACTER::weapon_break(int p0)
{
    classWEAPON* result = mpWeapon[p0];
    if ((result != 0)) {
        *(short*)((char *)result + 898) = -1;
    }
    return result;
}

#endif
