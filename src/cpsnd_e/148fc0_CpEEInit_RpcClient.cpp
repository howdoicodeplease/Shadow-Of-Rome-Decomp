// Recovered from cpsnd_e.cpp: CpEEInit_RpcClient at 0x148fc0, 468 bytes.
// small clean C

// CpEEInit_RpcClient at 0x148fc0, 468 bytes. Recovered from cpsnd_e.c.
// Binds the three sound-driver RPC servers (0x77777777, 0x77777778,
// 0x77777780), waiting one alarm tick between attempts until each binds.

#ifndef RECOVERED_CPEEINIT_RPCCLIENT_CPP
#define RECOVERED_CPEEINIT_RPCCLIENT_CPP

struct SEMA_PARAM {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct sceSifClientData {
    unsigned char rpcd[0x10];
    unsigned int command;
    void *buff;
    void *cbuf;
    void *end_function;
    void *end_param;
    void *serve;
    unsigned char _pad_28[0x30 - 0x28];
};

extern sceSifClientData DAT_004c91d0;
extern sceSifClientData DAT_004c9200;
extern sceSifClientData DAT_004c9230;
extern int DAT_004b1be8 __attribute__((section(".sdata")));
extern char DAT_0049df10[];

extern "C" int sceSifBindRpc(sceSifClientData *, unsigned int, int);
extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010ea60(int, void (*)(void), void *);
extern "C" int FUN_0010ed20(int);
extern "C" int FUN_0010ecf0(int);
extern "C" void FUN_00149260(void);

extern "C" void CpEEInit_RpcClient(void)
{
    do {
        SEMA_PARAM s;
        if (sceSifBindRpc(&DAT_004c91d0, 0x77777777, 0) < 0)
            FUN_00126f60(DAT_0049df10, 0x77777777);
        s.initCount = 0;
        s.maxCount = 1;
        DAT_004b1be8 = FUN_0010ece0(&s);
        if (DAT_004b1be8 >= 0) {
            FUN_0010ea60(1, FUN_00149260, 0);
            FUN_0010ed20(DAT_004b1be8);
            FUN_0010ecf0(DAT_004b1be8);
        }
    } while (DAT_004c91d0.serve == 0);
    do {
        SEMA_PARAM s;
        if (sceSifBindRpc(&DAT_004c9200, 0x77777778, 0) < 0)
            FUN_00126f60(DAT_0049df10, 0x77777778);
        s.initCount = 0;
        s.maxCount = 1;
        DAT_004b1be8 = FUN_0010ece0(&s);
        if (DAT_004b1be8 >= 0) {
            FUN_0010ea60(1, FUN_00149260, 0);
            FUN_0010ed20(DAT_004b1be8);
            FUN_0010ecf0(DAT_004b1be8);
        }
    } while (DAT_004c9200.serve == 0);
    do {
        SEMA_PARAM s;
        if (sceSifBindRpc(&DAT_004c9230, 0x77777780, 0) < 0)
            FUN_00126f60(DAT_0049df10, 0x77777780);
        s.initCount = 0;
        s.maxCount = 1;
        DAT_004b1be8 = FUN_0010ece0(&s);
        if (DAT_004b1be8 >= 0) {
            FUN_0010ea60(1, FUN_00149260, 0);
            FUN_0010ed20(DAT_004b1be8);
            FUN_0010ecf0(DAT_004b1be8);
        }
    } while (DAT_004c9230.serve == 0);
}

#endif
