// Recovered from cpsnd_e.cpp: _CpEEComPublishThread at 0x1478b0, 1112 bytes.
// clean C; the busy-RPC wait is a static inline (its SEMA_PARAM is not in DWARF); case order sets the compare chain

// _CpEEComPublishThread at 0x1478b0 (cpsnd_e.c)
// The EE command publish thread: sleeps until commands are queued, then
// sends each queued slot to the IOP sound driver over SIF RPC (waiting a
// tick while the RPC is busy), with the send size picked from the command,
// clears the slot and, once the queue is empty, sends the end command and
// releases the queue lock.

#ifndef RECOVERED__CPEECOMPUBLISHTHREAD_CPP
#define RECOVERED__CPEECOMPUBLISHTHREAD_CPP

struct SEMA_PARAM {
    int count;
    int max_count;
    int init_count;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

extern int DAT_004c9260[32];
extern unsigned char DAT_004c92e0[32][800];
extern signed char DAT_004b1bc0 __attribute__((section(".sdata")));
extern signed char DAT_004b1bc4 __attribute__((section(".sdata")));
extern int DAT_004b1bd4 __attribute__((section(".sdata")));
extern int DAT_004b1bd8 __attribute__((section(".sdata")));
extern int DAT_004b1bdc __attribute__((section(".sdata")));
extern int DAT_004b1be8 __attribute__((section(".sdata")));
extern unsigned char DAT_004c91d0[];
extern unsigned char DAT_004d2bc0[];
extern char DAT_0049dae0[];
extern char DAT_0049db40[];

extern "C" int FUN_0010ed20(int);
extern "C" int FUN_0010ed00(int);
extern "C" int FUN_0010ec70(int);
extern "C" int FUN_0010ec50(int);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010ecf0(int);
extern "C" int FUN_0010ea60(int, void (*)(int, unsigned short, void *), void *);
extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_00112e28(void *);
extern "C" int FUN_00112c28(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);
extern "C" void *memset(void *, int, unsigned int);
void _CpCB_CpDelayThread(int, unsigned short, void *);

static inline void CpDelayThread(void)
{
    SEMA_PARAM param;

    FUN_00126f60(DAT_0049dae0);
    param.init_count = 0;
    param.max_count = 1;
    DAT_004b1be8 = FUN_0010ece0(&param);
    if (DAT_004b1be8 >= 0) {
        FUN_0010ea60(1, _CpCB_CpDelayThread, 0);
        FUN_0010ed20(DAT_004b1be8);
        FUN_0010ecf0(DAT_004b1be8);
    }
}

void _CpEEComPublishThread(void *arg)
{
    int sifret;
    unsigned int rpc_command;
    void *data;

    while (1) {
        FUN_0010ed20(DAT_004b1bd4);
        if (DAT_004b1bc0 == DAT_004b1bc4) {
            FUN_0010ed00(DAT_004b1bd8);
            continue;
        }
        FUN_0010ec70(DAT_004b1bdc);
        while (DAT_004b1bc0 != DAT_004b1bc4) {
            while (FUN_00112e28(DAT_004c91d0) == 1)
                CpDelayThread();
            rpc_command = DAT_004c9260[DAT_004b1bc4];
            data = DAT_004c92e0[DAT_004b1bc4];
            switch (rpc_command & 0xffff0000) {
            case 0x50000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 0, DAT_004d2bc0, 800, 0, 0);
                break;
            case 0x130000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 0, DAT_004d2bc0, 28, 0, 0);
                break;
            case 0x2b0000:
            case 0x120000:
            case 0x10000:
            case 0x20000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 0, DAT_004d2bc0, 4, 0, 0);
                break;
            case 0xa0000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 800, DAT_004d2bc0, 4, 0, 0);
                break;
            case 0x260000:
            case 0x270000:
            case 0x2d0000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 800, DAT_004d2bc0, 4, 0, 0);
                break;
            case 0:
            case 0x280000:
            case 0x290000:
            case 0x2a0000:
            case 0x2c0000:
            case 0x2e0000:
            case 0x310000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 0, DAT_004d2bc0, 4, 0, 0);
                break;
            case 0x300000:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 800, DAT_004d2bc0, 4, 0, 0);
                break;
            default:
                sifret = FUN_00112c28(DAT_004c91d0, rpc_command, 0, data, 800, DAT_004d2bc0, 4, 0, 0);
                break;
            }
            if (sifret < 0)
                FUN_00126f60(DAT_0049db40, sifret);
            memset(DAT_004c92e0[DAT_004b1bc4], 0, 800);
            DAT_004c9260[DAT_004b1bc4] = 0;
            DAT_004b1bc4++;
            if (DAT_004b1bc4 >= 32)
                DAT_004b1bc4 = 0;
            if (DAT_004b1bc0 == DAT_004b1bc4) {
                FUN_00112c28(DAT_004c91d0, 0xff0000, 0, data, 0, DAT_004d2bc0, 4, 0, 0);
                FUN_0010ed00(DAT_004b1bd8);
            }
        }
        FUN_0010ec50(DAT_004b1bdc);
    }
}

#endif
