extern unsigned char DAT_004b8a70[] __attribute__((section(".sdata")));

class TASK_WORK {
public:
    int Id;
    unsigned char Status;
    unsigned char Sleep_cnt;
    unsigned char _pad0[2];
    unsigned int Stack_size;
    void *pStack;
    struct {
        int status;
        void (*entry)(void *);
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
    } Thread;
};

class classTASK {
public:
    TASK_WORK mWork[6];
    void execute(unsigned char id, void *entry);
};

void classTASK::execute(unsigned char id, void *entry)
{
    mWork[id].Thread.entry = (void (*)(void *))entry;
    mWork[id].Thread.stack = mWork[id].pStack;
    mWork[id].Thread.stackSize = mWork[id].Stack_size;
    mWork[id].Thread.initPriority = id + 0x20;
    mWork[id].Thread.gpReg = DAT_004b8a70;
    mWork[id].Status = 2;
}
