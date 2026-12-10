#ifndef RECOVERED_C_VRAM_CLUT_FRAME_CREATE_CPP
#define RECOVERED_C_VRAM_CLUT_FRAME_CREATE_CPP

#include "include/recovered_types.h"

// Recovered from c_vram.cpp: clut_frame_create at 0x1300d0, 28 bytes, linkage clut_frame_create__9classVRAMFUiUiUs, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sh 1120; sw 1124; sh 1122) ending in jr ra.
// Member names come from the DWARF record for classVRAM,
// resolved through its base-class chain.

void classVRAM::clut_frame_create(unsigned int p0, unsigned int p1, unsigned short p2)
{
    mClut_frame[p0].mBase_adr = p1;
    mClut_frame[p0].mCapacity = (p2 & 65535);
    mClut_frame[p0].mOfs = 0;
}

#endif
