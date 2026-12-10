#ifndef RECOVERED_C_EM_CTRLCODE_PROG_BREAK_CPP
#define RECOVERED_C_EM_CTRLCODE_PROG_BREAK_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: prog_break at 0x22dc50, 68 bytes, linkage prog_break__16classEM_CTRLCODEFv, return void.
//
// Retail code: 9 store(s) through the object or
// a derived base (sb 4; sw 72; sw 1484; sb 1588; sb 38; sw 1584; sb 4; sw 72; sb 1590) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::prog_break()
{
    if ((mpCurrent_thread != 0)) {
        (mpCurrent_thread)->status = 0;
        (mpCurrent_thread)->pSleep_adr = 0;
    }
    mpEmc_suspend_delay_adr = 0;
    mEmc_task_wait_flag = 0;
    mEmc_thread_work[0].mask_flag = 0;
    *(unsigned int*)&mTask_rno0 = 0;
    (mpCurrent_thread)->status = 0;
    (mpCurrent_thread)->pSleep_adr = 0;
    mEmc_prog_break_flag = 1;
}

#endif
