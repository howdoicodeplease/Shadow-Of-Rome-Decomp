#ifndef RECOVERED_C_EMNPC_CORE_FRACTURE_CHECK_CPP
#define RECOVERED_C_EMNPC_CORE_FRACTURE_CHECK_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::fracture_check at
// 0x245750, 52 bytes. Tests a part bit, using the global override when set.

int classEMNPC_CORE::fracture_check(int parts)
{
    if ((*(unsigned char*)0x551403 & 4) != 0)
        return 1 << parts;
    return *(int*)((char*)this + 0x760) & (1 << parts);
}

#endif
