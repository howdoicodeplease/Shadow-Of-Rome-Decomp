// Recovered from c_bgm_task.cpp: Bgm_task_main at 0x2f8060, 192 bytes.
// Bgm_task_main: switch with 0->1 fallthrough in endless loop

#ifndef RECOVERED_BGM_TASK_MAIN_CPP
#define RECOVERED_BGM_TASK_MAIN_CPP

// Bgm_task_main (0x2f8060): task entry of the BGM task. Clears the task's
// routine numbers, then each frame runs task_init (step 0, falling into
// step 1) and task_move (step 1); any other step resets the routine
// numbers and exits the task. Sleeps one frame per loop.

class classTASK {
public:
    void exit();
    void sleep(unsigned char);
};

class classBGM_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;

    void task_init();
    void task_move();
};

extern classBGM_TASK Bgm_task;
extern classTASK DAT_004bd720;

void Bgm_task_main(void)
{
    Bgm_task.mRno0 = 0;
    Bgm_task.mRno1 = 0;
    Bgm_task.mRno2 = 0;
    Bgm_task.mRno3 = 0;
    while (1) {
        switch (Bgm_task.mRno0) {
        case 0:
            Bgm_task.task_init();
        case 1:
            Bgm_task.task_move();
            break;
        default:
            Bgm_task.mRno0 = 0;
            Bgm_task.mRno1 = 0;
            Bgm_task.mRno2 = 0;
            Bgm_task.mRno3 = 0;
            DAT_004bd720.exit();
            break;
        }
        DAT_004bd720.sleep(1);
    }
}

#endif
