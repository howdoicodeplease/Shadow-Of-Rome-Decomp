#ifndef RECOVERED_PLACEMENT_NEW_CPP
#define RECOVERED_PLACEMENT_NEW_CPP

// Recovered from placement_new.cpp: __nw at 0x226b20, 8 bytes.
// Placement new returns its memory argument unchanged.

void* operator new(unsigned int, void* pMem)
{
    return pMem;
}

#endif
