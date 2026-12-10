#ifndef RECOVERED_C_COCKPIT_NPC_GAUGE_OFF_CPP
#define RECOVERED_C_COCKPIT_NPC_GAUGE_OFF_CPP

#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: NPC_Gauge_off at 0x201460, 28 bytes, linkage NPC_Gauge_off__Fv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 0; sb 0; sb 0) ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

void NPC_Gauge_off()
{
    *(unsigned char*)((char *)0x5039E5) = 0;
    *(unsigned char*)((char *)0x5039E6) = 0;
    *(unsigned char*)((char *)0x5039E7) = 0;
}

#endif
