#ifndef RECOVERED_C_TASK_STACK_ALLOC_CPP
#define RECOVERED_C_TASK_STACK_ALLOC_CPP

#include "include/recovered_types.h"

// Recovered from c_task.cpp: stack_alloc at 0x12e330, 20 bytes, linkage stack_alloc__9classTASKFUiUiUi, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 12; sw 8) ending in jr ra.
// Member names come from the DWARF record for classTASK,
// resolved through its base-class chain.

void classTASK::stack_alloc(unsigned int p0, unsigned int p1, unsigned int p2)
{
    mWork[p0].pStack = (void*)p1;
    mWork[p0].Stack_size = p2;
}

#endif
