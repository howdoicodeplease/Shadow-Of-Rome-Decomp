// Recovered from c_jump_map_task.cpp: Jump_map_task_main at 0x30e3b0, 384 bytes.

#ifndef RECOVERED_JUMP_MAP_TASK_MAIN_CPP
#define RECOVERED_JUMP_MAP_TASK_MAIN_CPP

// Sibling clone of Result_task_main (0x3dda90) onto Jump_map_task_main (0x30e3b0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_result_task.cpp: Jump_map_task_main at 0x3dda90, 256 bytes.
// Jump_map_task_main matched (group2)

#ifndef RECOVERED_RESULT_TASK_MAIN_CPP
#define RECOVERED_RESULT_TASK_MAIN_CPP

// Jump_map_task_main at 0x3dda90 (c_result_task.cpp).

class classTASK;

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char mRno3;           // +0x3
};

extern classRESULT_TASK DAT_00555980;
extern classTASK DAT_004bd720;

extern "C" void task_init(classRESULT_TASK *);
extern "C" void move_init(classRESULT_TASK *);
extern "C" void move_main(classRESULT_TASK *);
extern "C" void chain_to_game(classRESULT_TASK *);
extern "C" void chain(classTASK *, void (*)(void));
extern "C" void Game_main__Fv(void);
extern unsigned int DAT_004ea170[5];
extern unsigned int DAT_004ea184[5];
extern "C" void sleep(classTASK *, unsigned char);

void Jump_map_task_main(void)
{
    DAT_00555980.mRno0 = 0;
    DAT_00555980.mRno1 = 0;
    DAT_00555980.mRno2 = 0;
    DAT_00555980.mRno3 = 0;
    for (;;) {
        switch (DAT_00555980.mRno0) {
        case 0:
            task_init(&DAT_00555980);
            break;
        case 1:
            switch (DAT_00555980.mRno1) {
            case 0:
                move_init(&DAT_00555980);
                break;
            case 1:
                move_main(&DAT_00555980);
                break;
            case 2:
                chain_to_game(&DAT_00555980);
                break;
            }
            break;
        default: {
            DAT_00555980.mRno0 = 0;
            DAT_00555980.mRno1 = 0;
            DAT_00555980.mRno2 = 0;
            DAT_00555980.mRno3 = 0;
            DAT_004ea184[0] = 0;
            DAT_004ea170[0] = 0;
            DAT_004ea184[1] = 0;
            DAT_004ea170[1] = 0;
            DAT_004ea184[2] = 0;
            DAT_004ea170[2] = 0;
            DAT_004ea184[3] = 0;
            DAT_004ea170[3] = 0;
            DAT_004ea184[4] = 0;
            DAT_004ea170[4] = 0;
            chain(&DAT_004bd720, Game_main__Fv);
            break;
        }
        }
        sleep(&DAT_004bd720, 1);
    }
}

#endif

#endif
