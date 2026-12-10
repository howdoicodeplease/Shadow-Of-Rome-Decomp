// Recovered from cms_ee.cpp: Cms_PulSendData at 0x27e670, 88 bytes.

#ifndef RECOVERED_CMS_PULSENDDATA_CPP
#define RECOVERED_CMS_PULSENDDATA_CPP

#include "include/vu0.h"

class CMS_EE_SEND_DATA;

extern "C" void retail_cms_enter();
extern "C" void retail_cms_leave();
extern "C" CMS_EE_SEND_DATA* Cms_SendDataStack[];
extern "C" volatile int Cms_SendDataCnt __attribute__((section(".sdata")));

CMS_EE_SEND_DATA* Cms_PulSendData()
{
    retail_cms_enter();
    const int next = --Cms_SendDataCnt;
    if (next < 0) {
        EeBreak();
    }
    CMS_EE_SEND_DATA* item = Cms_SendDataStack[Cms_SendDataCnt];
    retail_cms_leave();
    return item;
}

#endif
