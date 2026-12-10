#ifndef RECOVERED_C_WORLD_MAP_INIT_CPP
#define RECOVERED_C_WORLD_MAP_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_world_map.cpp: init at 0x28bdb0, 28 bytes, linkage init__14classWORLD_MAPFv, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sw 0; sw 4; sw 8; sw 12; sw 16; sw 20) ending in jr ra.
// Member names come from the DWARF record for classWORLD_MAP,
// resolved through its base-class chain.

void classWORLD_MAP::init()
{
    mRoute_area_num = 0;
    mpRoute_info_list = 0;
    mMap_list_num = 0;
    mpMap_list_adr = 0;
    mpLocal_map_entry_tag = 0;
    mpLocal_map_entry_last = 0;
}

#endif
