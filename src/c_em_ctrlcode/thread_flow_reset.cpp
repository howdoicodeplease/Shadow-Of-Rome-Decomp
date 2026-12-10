#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_FLOW_RESET_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_FLOW_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_flow_reset at 0x22dab0, 32 bytes, linkage thread_flow_reset__16classEM_CTRLCODEFi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 212) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_flow_reset(int p0)
{
    EMC_THREAD_WORK* pEmc_thread_work = &mEmc_thread_work[p0];
    *(unsigned int*)&pEmc_thread_work->flow_no = 0;
}

#endif
