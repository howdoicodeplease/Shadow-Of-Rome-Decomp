#ifndef RECOVERED_C_EMNPC_UNIT_EMNPC_UNIT_QUIT_CPP
#define RECOVERED_C_EMNPC_UNIT_EMNPC_UNIT_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_unit.cpp: emnpc_unit_quit at 0x28d060, 56 bytes, linkage emnpc_unit_quit__15classEMNPC_UNITFv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 20; sw 2560; sb 0) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_UNIT,
// resolved through its base-class chain.

void classEMNPC_UNIT::emnpc_unit_quit()
{
    *(unsigned int*)&mRno0 = 2;
    if ((mEm_controller.mCtrl_env_type == 1)) {
        *(unsigned int*)((char *)mEm_controller.mpCtrl_env_class + 2560) = 0;
    }
    else {
        mBe_flag = 8;
    }
}

#endif
