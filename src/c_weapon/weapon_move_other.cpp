#ifndef RECOVERED_C_WEAPON_WEAPON_MOVE_OTHER_CPP
#define RECOVERED_C_WEAPON_WEAPON_MOVE_OTHER_CPP

#include "include/recovered_types.h"

// Recovered from c_weapon.cpp: classWEAPON::weapon_move_other at 0x1a3f90,
// 24 bytes. Sets a 64-bit flag word.

void classWEAPON::weapon_move_other()
{
    *(unsigned long long*)((char*)this + 0x20) |= 0x0020000000000000ULL;
}

#endif
