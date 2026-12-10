#ifndef RECOVERED_C_COCKPIT_SET_SEARCH_COMMON_STATUS_CPP
#define RECOVERED_C_COCKPIT_SET_SEARCH_COMMON_STATUS_CPP

#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: set_search_common_status at 0x201bc0, 12 bytes, linkage set_search_common_status__FSc, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 0) ending in jr ra.
// The body is a raw byte access through the parameter; the
// pointee is not a class type in the debug data.

void set_search_common_status(signed char p0)
{
    *(unsigned char*)((char *)0x5039E1) = p0;
}

#endif
