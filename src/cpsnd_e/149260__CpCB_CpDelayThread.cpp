// Recovered from cpsnd_e.cpp: _CpCB_CpDelayThread at 0x149260, 36 bytes.

#ifndef RECOVERED__CPCB_CPDELAYTHREAD_CPP
#define RECOVERED__CPCB_CPDELAYTHREAD_CPP

#include "include/vu0.h"

extern "C" int iSignalSema(int semaphore);
extern "C" int delay_sema_id __attribute__((section(".sdata")));

void _CpCB_CpDelayThread(int, unsigned short, void*)
{
    iSignalSema(delay_sema_id);
    // Complete the callback's EE synchronization and interrupt sequence.
    EeSyncEi();
}

#endif
