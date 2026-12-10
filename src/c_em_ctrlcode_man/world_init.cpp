#ifndef RECOVERED_C_EM_CTRLCODE_MAN_WORLD_INIT_CPP
#define RECOVERED_C_EM_CTRLCODE_MAN_WORLD_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode_man.cpp: world_init at 0x26b480, 12 bytes, linkage world_init__20classEM_CTRLCODE_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 0; sw 8) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE_MAN,
// resolved through its base-class chain.

void classEM_CTRLCODE_MAN::world_init()
{
    mpEmc_info_world = 0;
    mpEmc_info_last_world = 0;
}

#endif
