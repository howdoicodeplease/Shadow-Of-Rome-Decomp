#ifndef RECOVERED_C_SCR_SCISSOR_AUTO_CPP
#define RECOVERED_C_SCR_SCISSOR_AUTO_CPP

#include "include/recovered_types.h"

// Recovered from c_scr.cpp: classMODEL_SCR::scissor_auto at 0x223a20, 8 bytes.
// Clears the 16-byte scissor vector.

void classMODEL_SCR::scissor_auto()
{
    *(__int128*)((char*)this + 0x120) = 0;
}

#endif
