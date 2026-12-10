#ifndef RECOVERED_C_EM_CTRLCODE_TASK_WAIT_BREAK_CPP
#define RECOVERED_C_EM_CTRLCODE_TASK_WAIT_BREAK_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: task_wait_break at 0x22dc20, 36 bytes, linkage task_wait_break__16classEM_CTRLCODEFP15EMC_THREAD_WORK, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sb 4; sw 72; sw 1484; sb 1588; sb 38; sw 1584) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::task_wait_break(EMC_THREAD_WORK* p0)
{
    if ((p0 != 0)) {
        p0->status = 0;
        p0->pSleep_adr = 0;
    }
    mpEmc_suspend_delay_adr = 0;
    mEmc_task_wait_flag = 0;
    mEmc_thread_work[0].mask_flag = 0;
    *(unsigned int*)&mTask_rno0 = 0;
}

#endif
