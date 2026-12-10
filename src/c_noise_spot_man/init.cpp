#ifndef RECOVERED_C_NOISE_SPOT_MAN_INIT_CPP
#define RECOVERED_C_NOISE_SPOT_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_noise_spot_man.cpp: init at 0x212b60, 20 bytes, linkage init__19classNOISE_SPOT_MANFv, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sw 0; sw 4; sw 8; sw 12) ending in jr ra.
// Member names come from the DWARF record for classNOISE_SPOT_MAN,
// resolved through its base-class chain.

void classNOISE_SPOT_MAN::init()
{
    mpSpot_work_tag = 0;
    mpSpot_work_last = 0;
    mpObstruct_work_tag = 0;
    mpObstruct_work_last = 0;
}

#endif
