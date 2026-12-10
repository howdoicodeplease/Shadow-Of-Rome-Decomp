// Recovered from c_task.cpp: manager at 0x12e230, 256 bytes.
// small thread clean C, 3.0b50

#ifndef RECOVERED_MANAGER_CPP
#define RECOVERED_MANAGER_CPP

// classTASK::manager  0x12e230  (256 bytes)  from c_task.cpp
// Steps the six task slots: a new task (2) gets its thread created and
// started; a sleeping task (1) counts down and is woken; a finished task
// (4) is marked done (127) and signals the task semaphore. Done tasks are
// cleared, and their thread is terminated and deleted.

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

struct TASK_WORK {
    int mThread_id;        // +0x0
    unsigned char mStat;   // +0x4
    unsigned char mWait;   // +0x5
    unsigned char _pad_6[0x10 - 0x6];
    ThreadParam mParam;    // +0x10
};

extern "C" int CreateThread(ThreadParam *);
extern "C" int StartThread(int, void *);
extern "C" int WakeupThread(int);
extern "C" int SignalSema(int);
extern "C" int TerminateThread(int);
extern "C" int DeleteThread(int);

class classTASK {
public:
    TASK_WORK mTask[6];    // +0x0
    TASK_WORK *mpCur;      // +0x180
    unsigned char _pad_184[0x19c - 0x184];
    int mSema_id;          // +0x19c
    void manager(void);
};

void classTASK::manager(void)
{
    TASK_WORK *pTw;
    TASK_WORK *pEnd;

    pTw = mTask;
    pEnd = &mTask[6];
    do {
        mpCur = pTw;
        switch (pTw->mStat) {
        case 2:
            pTw->mThread_id = CreateThread(&pTw->mParam);
            StartThread(pTw->mThread_id, 0);
            goto end;
        case 1:
            if (--pTw->mWait > 0)
                break;
            WakeupThread(pTw->mThread_id);
        case 4:
        end:
            pTw->mStat = 127;
            SignalSema(mSema_id);
            break;
        }
        switch (pTw->mStat) {
        case 127:
            pTw->mStat = 0;
        case 2:
            TerminateThread(pTw->mThread_id);
            DeleteThread(pTw->mThread_id);
            break;
        }
    } while (++pTw < pEnd);
}

#endif
