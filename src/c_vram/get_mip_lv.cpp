#ifndef RECOVERED_C_VRAM_GET_MIP_LV_CPP
#define RECOVERED_C_VRAM_GET_MIP_LV_CPP

#include "include/recovered_types.h"

// Recovered from c_vram.cpp: get_mip_lv at 0x12ea70, 24 bytes, linkage get_mip_lv__15classTEX_HANDLEFi, return unsigned int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for classTEX_HANDLE,
// resolved through its base-class chain.

unsigned int classTEX_HANDLE::get_mip_lv(int p0)
{
    return *(unsigned char*)((char *)this + (p0 * 24) + 17);
}

#endif
