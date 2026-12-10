#ifndef RECOVERED_C_EM_CTRLCODE_MAN_AREA_INIT_CPP
#define RECOVERED_C_EM_CTRLCODE_MAN_AREA_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode_man.cpp: area_init at 0x26b470, 12 bytes, linkage area_init__20classEM_CTRLCODE_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 4; sw 12) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE_MAN,
// resolved through its base-class chain.

void classEM_CTRLCODE_MAN::area_init()
{
    mpEmc_info_local = 0;
    mpEmc_info_last_local = 0;
}

#endif
