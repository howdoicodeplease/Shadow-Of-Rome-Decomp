#ifndef RECOVERED_C_COCKPIT_PEEPING_DOOR_MOVE_CPP
#define RECOVERED_C_COCKPIT_PEEPING_DOOR_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: Peeping_Door_Move at 0x200d80, 16 bytes, linkage Peeping_Door_Move__Fv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 0) ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

void Peeping_Door_Move()
{
    *(unsigned char*)((char *)0x5039E4) = 1;
}

#endif
