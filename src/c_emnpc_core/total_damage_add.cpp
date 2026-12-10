#ifndef RECOVERED_C_EMNPC_CORE_TOTAL_DAMAGE_ADD_CPP
#define RECOVERED_C_EMNPC_CORE_TOTAL_DAMAGE_ADD_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::total_damage_add at
// 0x24cfc0, 48 bytes.

void classEMNPC_CORE::total_damage_add(int dmg)
{
    *(short*)((char*)this + 0x726) =
        *(short*)((char*)this + 0x726) + (short)dmg;
    if (*(short*)((char*)this + 0x728) < 1)
        *(short*)((char*)this + 0x728) = *(short*)((char*)this + 0x72a);
}

#endif
