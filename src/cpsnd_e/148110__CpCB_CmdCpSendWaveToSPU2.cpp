// Recovered from cpsnd_e.cpp: _CpCB_CmdCpSendWaveToSPU2 at 0x148110, 28 bytes.
// Same body as _CpCB_CmdCpSendDataIOPToSPU2 with bit 0 cleared (~1u) instead of bit 1. Inline asm sync/ei reproduces the assembly-only body exactly.

#ifndef RECOVERED__CPCB_CMDCPSENDWAVETOSPU2_CPP
#define RECOVERED__CPCB_CMDCPSENDWAVETOSPU2_CPP

#include "include/vu0.h"

void _CpCB_CmdCpSendWaveToSPU2(void *data)
{
    *(unsigned int *)data &= ~1u;
    EeSyncEi();
}

#endif
