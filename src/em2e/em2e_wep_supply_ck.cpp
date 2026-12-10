#ifndef RECOVERED_EM2E_EM2E_WEP_SUPPLY_CK_CPP
#define RECOVERED_EM2E_EM2E_WEP_SUPPLY_CK_CPP

#include "include/recovered_types.h"

// Recovered from em2e.cpp: em2e_wep_supply_ck at 0x3789a0, 32 bytes, linkage em2e_wep_supply_ck__FP13classEMNPC_EX, return unsigned char.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 24) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

unsigned char em2e_wep_supply_ck(classEMNPC_EX* p0)
{
    unsigned short* pEmnpc_free = (unsigned short*)(p0->mEmnpc_free);
    if ((*(unsigned short*)&p0->mEmnpc_free[24] != 0)) {
        *(unsigned short*)&pEmnpc_free[12] = (*(unsigned short*)&p0->mEmnpc_free[24] + -1);
    }
    return 0;
}

#endif
