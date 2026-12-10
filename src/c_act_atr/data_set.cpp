#ifndef RECOVERED_C_ACT_ATR_DATA_SET_CPP
#define RECOVERED_C_ACT_ATR_DATA_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_act_atr.cpp: data_set at 0x1d8680, 20 bytes, linkage data_set__12classACT_ATRFPUcUi, return unsigned int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 60; sw 64) ending in jr ra.
// Member names come from the DWARF record for classACT_ATR,
// resolved through its base-class chain.

unsigned int classACT_ATR::data_set(unsigned char* p0, unsigned int p1)
{
    mpData_ptr = (ACT_ATR_DATA*)p0;
    mpData_src_ptr = (ACT_ATR_DATA*)((unsigned int)p0 + p1);
    return *(unsigned int*)((char *)(unsigned int)p0 + 4);
}

#endif
