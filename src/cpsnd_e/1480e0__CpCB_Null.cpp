// Recovered from cpsnd_e.cpp: _CpCB_Null at 0x1480e0, 12 bytes.

// Recovered from cpsnd_e.c: _CpCB_Null at 0x1480e0, 12 bytes.
// Null command callback: sync and ei, as its siblings do.

#ifndef RECOVERED__CPCB_NULL_CPP
#define RECOVERED__CPCB_NULL_CPP

#include "include/vu0.h"

void _CpCB_Null(void *)
{
    EeSyncEi();
}

#endif
