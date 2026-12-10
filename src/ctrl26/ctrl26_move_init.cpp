#ifndef RECOVERED_CTRL26_CTRL26_MOVE_INIT_CPP
#define RECOVERED_CTRL26_CTRL26_MOVE_INIT_CPP

#include "include/recovered_types.h"

// Recovered from ctrl26.cpp: ctrl26_move_init at 0x3ab9d0, 32 bytes, linkage ctrl26_move_init__FP9classCTRL, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 21; sb 48; sb 47; sb 46) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl26_move_init(classCTRL* p0)
{
    void* pFree = p0->mpFree;
    p0->mRno1 = ((unsigned int)(p0->mRno1) + 1);
    *(unsigned char*)((char *)pFree + 48) = 0;
    *(unsigned char*)((char *)pFree + 47) = 0;
    *(unsigned char*)((char *)pFree + 46) = 0;
}

#endif
