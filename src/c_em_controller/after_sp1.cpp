#ifndef RECOVERED_C_EM_CONTROLLER_AFTER_SP1_CPP
#define RECOVERED_C_EM_CONTROLLER_AFTER_SP1_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: after_sp1 at 0x237420, 12 bytes, linkage after_sp1__18classEM_CONTROLLERFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 2900) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::after_sp1()
{
    mpCurrent_param = (EMC_TASK_PARAM*)((unsigned int)this + 2500);
}

#endif
