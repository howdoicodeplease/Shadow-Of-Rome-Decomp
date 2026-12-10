#ifndef RECOVERED_BZIP2_CPK_GET_ORIGINAL_SIZE_CPP
#define RECOVERED_BZIP2_CPK_GET_ORIGINAL_SIZE_CPP

#include "include/recovered_types.h"

// Recovered from bzip2.cpp: CPK_get_original_size at 0x29fc70, 8 bytes, linkage CPK_get_original_size__FPv, return unsigned int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

unsigned int CPK_get_original_size(void* p0)
{
    return *(unsigned int*)((char *)(unsigned int)p0 + 8);
}

#endif
