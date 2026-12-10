#ifndef RECOVERED_C_EM_CONTROLLER_PL_PROTECT_TIMER_CTRL_CPP
#define RECOVERED_C_EM_CONTROLLER_PL_PROTECT_TIMER_CTRL_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: pl_protect_timer_ctrl at 0x233800, 40 bytes, linkage pl_protect_timer_ctrl__18classEM_CONTROLLERFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 2986; sb 2986) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::pl_protect_timer_ctrl()
{
    if ((mPl_protect_timer > 0)) {
        mPl_protect_timer = (mPl_protect_timer + -1);
    }
    else {
        mPl_protect_timer = 0;
    }
}

#endif
