// Recovered from cpsnd_e.cpp: CpCreateEEComReceiveThread at 0x148e70, 204 bytes.
// small thread clean C (extern C, .c unit)

#ifndef RECOVERED_CPCREATEEECOMRECEIVETHREAD_CPP
#define RECOVERED_CPCREATEEECOMRECEIVETHREAD_CPP

// CpCreateEEComReceiveThread  0x148e70  (204 bytes)  from cpsnd_e.c
// Creates the receive semaphore and the EE communication receive thread,
// then starts it.

struct SEMA_PARAM {
    int count;
    int max_count;
    int init_count;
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

extern int DAT_004b1bcc __attribute__((section(".sdata")));
extern int DAT_004b1bc8 __attribute__((section(".sdata")));
extern SEMA_PARAM DAT_004d0740;
extern THREAD_PARAM DAT_004cf6e0;
extern unsigned char DAT_004cf740[];
extern char DAT_0049de80[];
extern char _gp[] __attribute__((section(".sdata")));

extern "C" void _CpEEComReceiveThread(void *);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010eae0(THREAD_PARAM *);
extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_0010fe20(int, void *);

extern "C" void CpCreateEEComReceiveThread(int prio, int stacksize)
{
    DAT_004d0740.init_count = 0;
    DAT_004d0740.max_count = 1;
    DAT_004b1bcc = FUN_0010ece0(&DAT_004d0740);
    DAT_004cf6e0.stackSize = stacksize;
    DAT_004cf6e0.func = _CpEEComReceiveThread;
    DAT_004cf6e0.stack = DAT_004cf740;
    DAT_004cf6e0.gpReg = _gp;
    DAT_004cf6e0.initPriority = prio;
    DAT_004cf6e0.option = 0;
    DAT_004b1bc8 = FUN_0010eae0(&DAT_004cf6e0);
    if (DAT_004b1bc8 < 0)
        FUN_00126f60(DAT_0049de80);
    else
        FUN_0010fe20(DAT_004b1bc8, 0);
}

#endif
