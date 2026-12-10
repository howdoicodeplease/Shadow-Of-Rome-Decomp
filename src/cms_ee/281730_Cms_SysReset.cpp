// Recovered from cms_ee.cpp: Cms_SysReset at 0x281730, 308 bytes.
// Cms_SysReset with inlined Pul/CallRpc/Push send-data helpers

// Recovered from cms_ee.c: Cms_SysReset at 0x281730, 308 bytes.
// Pulls a send buffer off the 0x524920 stack (with interrupts off), fills
// a command 13 packet {0, 13, arg0, mode, arg1, arg2}, sends it to the
// IOP server under the 0x524668 lock (up to five tries, stopping on a
// zero result) and pushes the buffer back. Pul/Call/Push are inlined.

#ifndef RECOVERED_CMS_SYSRESET_CPP
#define RECOVERED_CMS_SYSRESET_CPP

#include "include/vu0.h"

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

extern "C" void retail_cms_enter();
extern "C" void retail_cms_leave();
extern "C" CMS_EE_SEND_DATA* Cms_SendDataStack[];
extern "C" volatile int Cms_SendDataCnt __attribute__((section(".sdata")));
extern void *DAT_00524668;
extern unsigned char DAT_00526960[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, int,
                            int, int, int);

static inline CMS_EE_SEND_DATA* Cms_PulSendData()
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

static inline void Cms_CallRpcIOPServer(unsigned int cmd, void *data, int size)
{
    ext_0010ed20(DAT_00524668);
    for (int i = 0; i < 5; i++) {
        if (ext_00112c28(DAT_00526960, cmd, 0, data, size, 0, 0, 0, 0) == 0)
            break;
    }
    ext_0010ed00(DAT_00524668);
}

static inline void Cms_PushSendData(CMS_EE_SEND_DATA *item)
{
    retail_cms_enter();
    Cms_SendDataStack[Cms_SendDataCnt] = item;
    Cms_SendDataCnt++;
    retail_cms_leave();
}

void Cms_SysReset(int mode, int arg0, int arg1, int arg2)
{
    CMS_EE_SEND_DATA *pData;

    pData = Cms_PulSendData();
    pData->m0 = 0;
    pData->m1 = 13;
    pData->m4 = mode;
    pData->m2 = arg0;
    pData->m8 = arg1;
    pData->mC = arg2;
    Cms_CallRpcIOPServer(0x30000, pData, 16);
    Cms_PushSendData(pData);
}

#endif
