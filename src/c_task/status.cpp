#ifndef RECOVERED_C_TASK_STATUS_CPP
#define RECOVERED_C_TASK_STATUS_CPP

#include "include/recovered_types.h"

// Recovered from c_task.cpp: status at 0x12e0e0, 16 bytes, linkage status__9classTASKFUi, return unsigned int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for classTASK,
// resolved through its base-class chain.

unsigned int classTASK::status(unsigned int p0)
{
    return (unsigned int)(mWork[p0].Status);
}

#endif
