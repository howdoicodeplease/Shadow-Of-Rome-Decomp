// Recovered from c_game_task.cpp: Game_main at 0x144150, 296 bytes.

#ifndef RECOVERED_GAME_MAIN_CPP
#define RECOVERED_GAME_MAIN_CPP

// Sibling clone of Result_task_main (0x3dda90) onto Game_main (0x144150) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_result_task.cpp: Game_main at 0x3dda90, 256 bytes.
// Game_main matched (group2)

#ifndef RECOVERED_RESULT_TASK_MAIN_CPP
#define RECOVERED_RESULT_TASK_MAIN_CPP

// Game_main at 0x3dda90 (c_result_task.cpp).

class classTASK;

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x3
    unsigned char mRno3;           // +0x3
};

extern classRESULT_TASK DAT_004c45b0;
extern classTASK DAT_004bd720;

extern "C" void task_init(classRESULT_TASK *);
extern "C" void task_move_init(classRESULT_TASK *);
extern "C" void task_move_main(classRESULT_TASK *);
extern "C" void task_move_clear(classRESULT_TASK *);
extern "C" void task_move_exit(classRESULT_TASK *);
extern "C" void task_exit(classRESULT_TASK *);
extern "C" void sleep(classTASK *, unsigned char);

void Game_main(void)
{
    DAT_004c45b0.mRno0 = 0;
    DAT_004c45b0.mRno1 = 0;
    DAT_004c45b0.mRno2 = 0;
    DAT_004c45b0.mRno3 = 0;
    for (;;) {
        switch (DAT_004c45b0.mRno0) {
        case 0:
            task_init(&DAT_004c45b0);
            break;
        case 1:
            switch (DAT_004c45b0.mRno1) {
            case 0:
                task_move_init(&DAT_004c45b0);
                break;
            case 1:
                task_move_main(&DAT_004c45b0);
                break;
            case 2:
                task_move_clear(&DAT_004c45b0);
                break;
            case 3:
                task_move_exit(&DAT_004c45b0);
                break;
            }
            break;
        default:
            task_exit(&DAT_004c45b0);
            break;
        }
        sleep(&DAT_004bd720, 1);
    }
}

#endif

#endif
