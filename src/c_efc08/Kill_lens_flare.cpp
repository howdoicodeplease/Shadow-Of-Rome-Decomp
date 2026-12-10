#ifndef RECOVERED_C_EFC08_KILL_LENS_FLARE_CPP
#define RECOVERED_C_EFC08_KILL_LENS_FLARE_CPP

#include "include/recovered_types.h"

// Recovered from c_efc08.cpp: Kill_lens_flare at 0x1a74a0, 16 bytes, linkage Kill_lens_flare__FPUc, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 16) ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

void Kill_lens_flare(unsigned char* p0)
{
    *(unsigned short*)((char *)p0 + 16) |= 32768;
}

#endif
