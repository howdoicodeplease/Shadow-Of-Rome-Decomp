// Recovered from c_result_task.cpp: Result_task_main at 0x3dda90, 256 bytes.
// Result_task_main matched (group2)

#ifndef RECOVERED_RESULT_TASK_MAIN_CPP
#define RECOVERED_RESULT_TASK_MAIN_CPP

// Result_task_main at 0x3dda90 (c_result_task.cpp).

class classTASK;

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char mRno3;           // +0x3
};

extern classRESULT_TASK Result_task;
extern classTASK DAT_004bd720;

extern "C" void task_init(classRESULT_TASK *);
extern "C" void move_init(classRESULT_TASK *);
extern "C" void move_main(classRESULT_TASK *);
extern "C" void chain_to_game(classRESULT_TASK *);
extern "C" void task_exit(classRESULT_TASK *);
extern "C" void sleep(classTASK *, unsigned char);

void Result_task_main(void)
{
    Result_task.mRno0 = 0;
    Result_task.mRno1 = 0;
    Result_task.mRno2 = 0;
    Result_task.mRno3 = 0;
    for (;;) {
        switch (Result_task.mRno0) {
        case 0:
            task_init(&Result_task);
            break;
        case 1:
            switch (Result_task.mRno1) {
            case 0:
                move_init(&Result_task);
            case 1:
                move_main(&Result_task);
                break;
            case 2:
                chain_to_game(&Result_task);
                break;
            }
            break;
        default:
            task_exit(&Result_task);
            break;
        }
        sleep(&DAT_004bd720, 1);
    }
}

#endif
