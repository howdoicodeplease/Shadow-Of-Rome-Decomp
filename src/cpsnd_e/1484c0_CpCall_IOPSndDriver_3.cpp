// Recovered from cpsnd_e.cpp: CpCall_IOPSndDriver_3 at 0x1484c0, 872 bytes.
// small clean C

// CpCall_IOPSndDriver_3 at 0x1484c0, 872 bytes (cpsnd_e.c).
// Sends a sound-driver command to the IOP over SIF RPC and waits for it.
// Before each call it waits, one alarm tick at a time, until the previous
// RPC on the client is done. Commands 0x10xxxx and 0x11xxxx also send an
// 800-byte payload and finish through a completion callback; 0x09xxxx sends
// the payload without one and 0xfexxxx sends nothing. Returns the receive
// buffer.

#ifndef RECOVERED_CPCALL_IOPSNDDRIVER_3_CPP
#define RECOVERED_CPCALL_IOPSNDDRIVER_3_CPP

struct SEMA_PARAM {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct sceSifClientData {
    unsigned char _pad_0[0x30];
};

extern int DAT_004b1be8 __attribute__((section(".sdata")));
extern void (*DAT_004b1bec)(void *) __attribute__((section(".sdata")));
extern char DAT_0049dd00[];
extern char DAT_0049dd60[];
extern sceSifClientData DAT_004c9230;
extern unsigned int DAT_004c91c0;
extern unsigned char DAT_004d3240[];

extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010ea60(int, void (*)(void), void *);
extern "C" int FUN_0010ed20(int);
extern "C" int FUN_0010ecf0(int);
extern "C" int FUN_00112e28(sceSifClientData *);
extern "C" int FUN_00112c28(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
extern "C" void FUN_00149260(void);
extern "C" void _CpCB_CmdCpSendDataIOPToSPU2(void *);
extern "C" void _CpCB_CmdCpSendWaveToSPU2(void *);

#define UNCACHED_FLAG ((unsigned int *)((unsigned int)&DAT_004c91c0 | 0x20000000))

#define WAIT_RPC() \
    while (FUN_00112e28(&DAT_004c9230) == 1) { \
        SEMA_PARAM s; \
        FUN_00126f60(DAT_0049dd00); \
        s.initCount = 0; \
        s.maxCount = 1; \
        DAT_004b1be8 = FUN_0010ece0(&s); \
        if (DAT_004b1be8 >= 0) { \
            FUN_0010ea60(1, FUN_00149260, 0); \
            FUN_0010ed20(DAT_004b1be8); \
            FUN_0010ecf0(DAT_004b1be8); \
        } \
    }

extern "C" void *CpCall_IOPSndDriver_3(unsigned int command, void *data)
{
    if (!data && !command)
        return 0;
    switch (command & 0xffff0000) {
    case 0x100000:
    case 0x110000:
        WAIT_RPC();
        switch (command & 0xffff0000) {
        case 0x100000:
            *UNCACHED_FLAG |= 1;
            DAT_004b1bec = _CpCB_CmdCpSendWaveToSPU2;
            break;
        case 0x110000:
            *UNCACHED_FLAG |= 2;
            DAT_004b1bec = _CpCB_CmdCpSendDataIOPToSPU2;
            break;
        }
        while (FUN_00112c28(&DAT_004c9230, command, 0, data, 800, DAT_004d3240, 4, DAT_004b1bec, UNCACHED_FLAG) != 0)
            ;
        return DAT_004d3240;
    case 0x90000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9230, command, 0, data, 800, DAT_004d3240, 4, 0, 0) != 0)
            ;
        break;
    case 0xfe0000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9230, command, 0, 0, 0, DAT_004d3240, 4, 0, 0) != 0)
            ;
        break;
    default:
        FUN_00126f60(DAT_0049dd60);
        break;
    }
    return DAT_004d3240;
}

#endif
