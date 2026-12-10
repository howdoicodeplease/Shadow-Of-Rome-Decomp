// Recovered from cms_ee.cpp: Cms_CreateCmsThread at 0x27db20, 252 bytes.
// small thread: Cms_CreateCmsThread

#ifndef RECOVERED_CMS_CREATECMSTHREAD_CPP
#define RECOVERED_CMS_CREATECMSTHREAD_CPP

// classCMS_EE::Cms_CreateCmsThread  0x27db20  (252 bytes)  from cms_ee.c
// Creates the stream lock semaphore, the stream thread (retrying each
// kernel call until it succeeds), starts the thread, then creates the
// command semaphore.

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct ThreadParam {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

extern "C" int CreateSema(SemaParam *);
extern "C" int CreateThread(ThreadParam *);
extern "C" int StartThread(int, void *);
extern char _gp[] __attribute__((section(".sdata")));

class classCMS_EE {
public:
    unsigned char _pad_0[0x6c0];
    ThreadParam mThread;  // +0x6c0
    unsigned char _pad_6f0[0x720 - 0x6f0];
    SemaParam mSema;      // +0x720
    SemaParam mCmd_sema;  // +0x738
    int mThread_id;       // +0x750
    unsigned char _pad_754[4];
    int mSema_id;         // +0x758
    int mCmd_sema_id;     // +0x75c
    void Cms_CreateCmsThread(void *func, void *stack, unsigned int stack_size);
};

void classCMS_EE::Cms_CreateCmsThread(void *func, void *stack, unsigned int stack_size)
{
    int id;

    mSema.maxCount = 1;
    mSema.initCount = 1;
    while ((id = CreateSema(&mSema)) < 0)
        ;
    mSema_id = id;
    mThread.entry = func;
    mThread.stack = stack;
    mThread.stackSize = stack_size;
    mThread.initPriority = 32;
    mThread.gpReg = _gp;
    while ((id = CreateThread(&mThread)) < 0)
        ;
    mThread_id = id;
    while ((id = StartThread(mThread_id, 0)) < 0)
        ;
    mCmd_sema.maxCount = 1;
    mCmd_sema.initCount = 1;
    while ((id = CreateSema(&mCmd_sema)) < 0)
        ;
    mCmd_sema_id = id;
}

#endif
