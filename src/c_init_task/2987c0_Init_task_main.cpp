// Recovered from c_init_task.cpp: Init_task_main at 0x2987c0, 312 bytes.
// inline task_exit, unrolled 5-loop

// Init_task_main at 0x2987c0, 312 bytes.

#ifndef RECOVERED_INIT_TASK_MAIN_CPP
#define RECOVERED_INIT_TASK_MAIN_CPP

class classINIT_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    void task_init();
    void task_exit();
};

class classTASK {
public:
    void chain(void (*func)());
    void sleep(unsigned char);
};

extern classINIT_TASK Init_task;
extern classTASK DAT_004bd720;
extern int DAT_004ea184[5];
extern int DAT_004ea170[5];
extern unsigned char DAT_004c4590;
extern unsigned int DAT_004ea168;

void Title_task_main();

inline void classINIT_TASK::task_exit()
{
    int i;

    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    for (i = 0; i < 5; i++) {
        DAT_004ea184[i] = 0;
        DAT_004ea170[i] = 0;
    }
    DAT_004c4590 = 0;
    DAT_004ea168 &= ~0x08000000;
    DAT_004bd720.chain(Title_task_main);
}

void Init_task_main()
{
    Init_task.mRno0 = 0;
    Init_task.mRno1 = 0;
    Init_task.mRno2 = 0;
    Init_task.mRno3 = 0;
    for (;;) {
        switch (Init_task.mRno0) {
        case 0:
            Init_task.task_init();
            break;
        case 1:
            Init_task.mRno0 = 2;
            break;
        default:
            Init_task.task_exit();
            break;
        }
        DAT_004bd720.sleep(1);
    }
}

#endif
