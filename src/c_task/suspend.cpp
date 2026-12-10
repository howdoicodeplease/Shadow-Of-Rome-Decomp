#ifndef RECOVERED_C_TASK_SUSPEND_CPP
#define RECOVERED_C_TASK_SUSPEND_CPP

#include "include/recovered_types.h"

// Recovered from c_task.cpp: suspend at 0x12e110, 24 bytes, linkage suspend__9classTASKFUi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 4) ending in jr ra.
// Member names come from the DWARF record for classTASK,
// resolved through its base-class chain.

void classTASK::suspend(unsigned int p0)
{
    mWork[p0].Status = ((unsigned int)(mWork[p0].Status) | 64);
}

#endif
