#ifndef RECOVERED_C_WIND_INIT_CPP
#define RECOVERED_C_WIND_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_wind.cpp: init at 0x245430, 40 bytes, linkage init__9classWINDFv, return void.
//
// Retail code: 9 store(s) through the object or
// a derived base (sb 32; sw 12; sw 8; sw 4; sw 0; sw 28; sw 24; sw 20; sw 16) ending in jr ra.
// Member names come from the DWARF record for classWIND,
// resolved through its base-class chain.

void classWIND::init()
{
    mBe_flag = 0;
    mSpd_w = 0;
    mSpd_z = 0;
    mSpd_y = 0;
    mSpd_x = 0;
    mAdd_w = 0;
    mAdd_z = 0;
    mAdd_y = 0;
    mAdd_x = 0;
}

#endif
