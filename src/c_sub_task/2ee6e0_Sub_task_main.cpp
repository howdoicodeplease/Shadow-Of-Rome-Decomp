// Recovered from c_sub_task.cpp: Sub_task_main at 0x2ee6e0, 224 bytes.
// exact

#ifndef RECOVERED_SUB_TASK_MAIN_CPP
#define RECOVERED_SUB_TASK_MAIN_CPP

class classSUB_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    void task_init();
    void task_move();
    void task_exit();
    void task_trans();
};

class classTASK {
public:
    void sleep(unsigned char);
};

extern classSUB_TASK Sub_task;
extern classTASK DAT_004bd720;
extern unsigned int DAT_004ea170;

void Sub_task_main()
{
    Sub_task.mRno0 = 0;
    Sub_task.mRno1 = 0;
    Sub_task.mRno2 = 0;
    Sub_task.mRno3 = 0;
    for (;;) {
        if (!(DAT_004ea170 & 0x40000)) {
            switch (Sub_task.mRno0) {
            case 0:
                Sub_task.task_init();
                break;
            case 2:
                Sub_task.task_move();
                break;
            case 4:
                Sub_task.task_exit();
                break;
            }
        }
        if (!(Sub_task.mRno0 > 2))
            Sub_task.task_trans();
        DAT_004bd720.sleep(1);
    }
}

#endif
