#ifndef RECOVERED_C_SNDDRV_SET_VOLUME_CURV_CPP
#define RECOVERED_C_SNDDRV_SET_VOLUME_CURV_CPP

#include "include/recovered_types.h"

// Recovered from c_snddrv.cpp: classSNDDRV::set_volume_curv at 0x226e40,
// 44 bytes. Forwards the curve to the active slot when one is loaded.

extern "C" void Snddrv_volume_curv_sub(void* slot, signed char* curve, int size);

void classSNDDRV::set_volume_curv(signed char* addr)
{
    void* slot = *(void**)((char*)this + 0x31b0);
    if (slot != 0)
        Snddrv_volume_curv_sub(slot, addr + 0x10, 0x280);
}

#endif
