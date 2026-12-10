#ifndef RECOVERED_C_WP_CHANGE_EXIT_CPP
#define RECOVERED_C_WP_CHANGE_EXIT_CPP

#include "include/recovered_types.h"

// Recovered from c_wp_change.cpp: exit at 0x318b50, 16 bytes, linkage exit__14classWP_CHANGEFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 0) ending in jr ra.
// Member names come from the DWARF record for classWP_CHANGE,
// resolved through its base-class chain.

int classWP_CHANGE::exit()
{
    *(unsigned char*)((char *)0x4EA14B) = 0;
    return -1;
}

#endif
