// Recovered from cpsnd_e.cpp: CpCreateEEComPublishThread at 0x147d10, 512 bytes.
// small clean C

// CpCreateEEComPublishThread at 0x147d10, 512 bytes. Recovered from cpsnd_e.c.
// Clears the 32 EE command slots, creates the publish semaphores and the
// publish thread (priority prio) and a second worker thread (priority 8),
// and starts both.

#ifndef RECOVERED_CPCREATEEECOMPUBLISHTHREAD_CPP
#define RECOVERED_CPCREATEEECOMPUBLISHTHREAD_CPP

struct SEMA_PARAM {
    int count;
    int max_count;
    int init_count;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct THREAD_PARAM {
    int status;
    void (*func)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
};

extern int DAT_004c9260[32];
extern unsigned char DAT_004c92e0[32][800];
extern unsigned char DAT_004b1bc0 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1bc4 __attribute__((section(".sdata")));
extern int DAT_004b1bd0 __attribute__((section(".sdata")));
extern int DAT_004b1bd4 __attribute__((section(".sdata")));
extern int DAT_004b1bd8 __attribute__((section(".sdata")));
extern int DAT_004b1bdc __attribute__((section(".sdata")));
extern int DAT_004b1be0 __attribute__((section(".sdata")));
extern SEMA_PARAM DAT_004d17c0;
extern SEMA_PARAM DAT_004d17e0;
extern SEMA_PARAM DAT_004d2840;
extern THREAD_PARAM DAT_004d0760;
extern THREAD_PARAM DAT_004d1800;
extern unsigned char DAT_004d07c0[];
extern unsigned char DAT_004d1840[];
extern char DAT_0049db90[];
extern char _gp[] __attribute__((section(".sdata")));

extern "C" void _CpEEComPublishThread(void *);
extern "C" void FUN_00147860(void *);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010eae0(THREAD_PARAM *);
extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_0010fe20(int, void *);
extern "C" int FUN_0010ec50(int);

extern "C" void CpCreateEEComPublishThread(int prio, int stacksize)
{
    int i;

    for (i = 0; i < 32; i++) {
        DAT_004c9260[i] = 0;
        memset(DAT_004c92e0[i], 0, 800);
    }
    DAT_004b1bc0 = 0;
    DAT_004b1bc4 = 0;
    DAT_004d17c0.init_count = 0;
    DAT_004d17c0.max_count = 1;
    DAT_004b1bd4 = FUN_0010ece0(&DAT_004d17c0);
    DAT_004d17e0.init_count = 1;
    DAT_004d17e0.max_count = 1;
    DAT_004b1bd8 = FUN_0010ece0(&DAT_004d17e0);
    DAT_004d0760.initPriority = prio;
    DAT_004d0760.func = _CpEEComPublishThread;
    DAT_004d0760.stack = DAT_004d07c0;
    DAT_004d0760.gpReg = _gp;
    DAT_004d0760.stackSize = stacksize;
    DAT_004d0760.option = 0;
    DAT_004b1bd0 = FUN_0010eae0(&DAT_004d0760);
    if (DAT_004b1bd0 < 0) {
        FUN_00126f60(DAT_0049db90);
        return;
    }
    FUN_0010fe20(DAT_004b1bd0, 0);
    DAT_004d2840.init_count = 0;
    DAT_004d2840.max_count = 1;
    DAT_004b1be0 = FUN_0010ece0(&DAT_004d2840);
    DAT_004d1800.stackSize = stacksize;
    DAT_004d1800.func = FUN_00147860;
    DAT_004d1800.stack = DAT_004d1840;
    DAT_004d1800.gpReg = _gp;
    DAT_004d1800.initPriority = 8;
    DAT_004d1800.option = 0;
    DAT_004b1bdc = FUN_0010eae0(&DAT_004d1800);
    if (DAT_004b1bdc < 0) {
        FUN_00126f60(DAT_0049db90);
        return;
    }
    FUN_0010fe20(DAT_004b1bdc, 0);
    FUN_0010ec50(DAT_004b1bdc);
}

#endif
