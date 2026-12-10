#ifndef RECOVERED_C_EMNPC_CORE_COUNTER_GUARD_REACTION_CHECK_CPP
#define RECOVERED_C_EMNPC_CORE_COUNTER_GUARD_REACTION_CHECK_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: counter_guard_reaction_check at 0x24cfa0, 32 bytes, linkage counter_guard_reaction_check__15classEMNPC_COREFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1838) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_CORE,
// resolved through its base-class chain.

int classEMNPC_CORE::counter_guard_reaction_check()
{
    if ((mCounter_guard_flag == 1)) {
        mCounter_guard_flag = 2;
    }
    return mCounter_guard_flag;
}

#endif
