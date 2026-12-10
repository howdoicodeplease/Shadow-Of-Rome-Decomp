#ifndef RECOVERED_CTRL34_CTRL34_MOVE_DIE_CPP
#define RECOVERED_CTRL34_CTRL34_MOVE_DIE_CPP

#include "include/recovered_types.h"

// Recovered from ctrl34.cpp: ctrl34_move_die at 0x3e8f40, 16 bytes, linkage ctrl34_move_die__FP9classCTRL, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 154) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl34_move_die(classCTRL* p0)
{
    *(unsigned char*)((char *)p0->mFree[0] + 154) = 1;
}

#endif
