// Recovered from cpsnd_e.cpp: _CpCB_CmdCpSendDataIOPToSPU2 at 0x1480f0, 28 bytes.
// Clears bit 1 of the word at data, then sync and ei. The 28-byte body was previously assembly-only; inline asm sync/ei reproduces it exactly.

#ifndef RECOVERED__CPCB_CMDCPSENDDATAIOPTOSPU2_CPP
#define RECOVERED__CPCB_CMDCPSENDDATAIOPTOSPU2_CPP

#include "include/vu0.h"

void _CpCB_CmdCpSendDataIOPToSPU2(void *data)
{
    *(unsigned int *)data &= ~2u;
    EeSyncEi();
}

#endif
