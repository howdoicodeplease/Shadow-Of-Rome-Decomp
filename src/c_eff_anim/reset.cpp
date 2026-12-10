#ifndef RECOVERED_C_EFF_ANIM_RESET_CPP
#define RECOVERED_C_EFF_ANIM_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_eff_anim.cpp: reset at 0x3e55a0, 16 bytes, linkage reset__12classEFFANIMFv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 0; sw 44; sw 88) ending in jr ra.
// Member names come from the DWARF record for classEFFANIM,
// resolved through its base-class chain.

void classEFFANIM::reset()
{
    mtex_anim_data[0].flag = 0;
    mtex_anim_data[1].flag = 0;
    mtex_anim_data[2].flag = 0;
}

#endif
