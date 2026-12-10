// Recovered from c_system.cpp: vsync_callback at 0x1e8f50, 100 bytes.

// Recovered from c_system.cpp: classSYSTEM::vsync_callback at 0x1e8f50, 100 bytes.
// VSync interrupt handler: on a pending flag, writes GS DISPFB1/DISPFB2,
// wakes the CMS thread, counts the frame, then sync and ei.

#ifndef RECOVERED_VSYNC_CALLBACK_CPP
#define RECOVERED_VSYNC_CALLBACK_CPP

#include "include/vu0.h"

class classSYSTEM {
public:
    int mVsyncCount;
    char pad[5];
    unsigned char mDispReq;

    static int vsync_callback(int);
};

extern classSYSTEM System;

extern "C" void Dvd_iWakeupCmsThread(void);

int classSYSTEM::vsync_callback(int)
{
    if (System.mDispReq) {
        System.mDispReq = 0;
        *(volatile unsigned long *)0x12000070 = 0x1038;
        *(volatile unsigned long *)0x12000090 = 0x1038;
    }
    Dvd_iWakeupCmsThread();
    System.mVsyncCount++;
    EeSyncEi();
    return 0;
}

#endif
