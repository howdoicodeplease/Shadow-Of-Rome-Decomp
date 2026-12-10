#ifndef RECOVERED_C_EM_CONTROLLER_AFTER_CPP
#define RECOVERED_C_EM_CONTROLLER_AFTER_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: after at 0x237430, 56 bytes, linkage after__18classEM_CONTROLLERFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 2900; sh 2978) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::after()
{
    mpCurrent_param = (EMC_TASK_PARAM*)(((unsigned int)this + (mEmc_run_thread * 100)) + 2100);
    mSuspicion_timer = (mSuspicion_timer + mSuspicion_timer_add);
}

#endif
