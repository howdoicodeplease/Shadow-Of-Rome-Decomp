#ifndef RECOVERED_C_WATER_INIT_CPP
#define RECOVERED_C_WATER_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_water.cpp: init at 0x307d90, 20 bytes, linkage init__10classWATERFv, return unsigned int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 0; sw 4; sw 8) ending in jr ra.
// Member names come from the DWARF record for classWATER,
// resolved through its base-class chain.

unsigned int classWATER::init()
{
    mpMemory = 0;
    mpMemory_release = 0;
    mpWater_surface = 0;
    return 1;
}

#endif
