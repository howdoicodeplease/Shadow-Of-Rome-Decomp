#ifndef RECOVERED_C_EM_CONTROLLER_TARGET_PROTECT_CPP
#define RECOVERED_C_EM_CONTROLLER_TARGET_PROTECT_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: target_protect at 0x234fe0, 40 bytes, linkage target_protect__18classEM_CONTROLLERFv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 1690; sb 1690; sw 1692) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::target_protect()
{
    if ((mpCharacter_target != 0)) {
        mProtect_target_group = *(unsigned char*)((char *)*(unsigned int*)&mpCharacter_target + 1104);
    }
    else {
        mProtect_target_group = -1;
    }
    mpCharacter_target = 0;
}

#endif
