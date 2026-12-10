// Recovered from c_complete_demo_task.cpp: Complete_demo_task_main at 0x3118d0, 432 bytes.
// big10 clean C

// Complete_demo_task_main at 0x3118d0, 432 bytes (c_complete_demo_task.cpp).
// Task loop of the completion demo: init, then move (init, main, chain to
// the game). Any other state resets the task and the two score tables and
// chains the game, or the title when the stage flag table says so.

#ifndef RECOVERED_COMPLETE_DEMO_TASK_MAIN_CPP
#define RECOVERED_COMPLETE_DEMO_TASK_MAIN_CPP

class classTASK;

class classCOMPLETE_DEMO_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char mRno3;           // +0x3
    void task_init(void);
    void move_init(void);
    void move_main(void);
    void chain_to_game(void);
};

extern classCOMPLETE_DEMO_TASK DAT_005559f0;
extern classTASK DAT_004bd720;
extern signed char DAT_004be2ff;
extern unsigned char DAT_00469f70[];
extern int DAT_004ea170[5];
extern int DAT_004ea184[5];

extern "C" void chain(classTASK *, void *);
extern "C" void sleep(classTASK *, unsigned char);
extern "C" void Game_main(void);
extern "C" void Title_task_main(void);

void Complete_demo_task_main(void)
{
    DAT_005559f0.mRno0 = 0;
    DAT_005559f0.mRno1 = 0;
    DAT_005559f0.mRno2 = 0;
    DAT_005559f0.mRno3 = 0;
    for (;;) {
        switch (DAT_005559f0.mRno0) {
        case 0:
            DAT_005559f0.task_init();
            break;
        case 1:
            switch (DAT_005559f0.mRno1) {
            case 0:
                DAT_005559f0.move_init();
            case 1:
                DAT_005559f0.move_main();
                break;
            case 2:
                DAT_005559f0.chain_to_game();
                break;
            }
            break;
        default:
            DAT_005559f0.mRno0 = 0;
            DAT_005559f0.mRno1 = 0;
            DAT_005559f0.mRno2 = 0;
            DAT_005559f0.mRno3 = 0;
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
            if (DAT_00469f70[DAT_004be2ff] == 0)
                chain(&DAT_004bd720, (void *)Game_main);
            else
                chain(&DAT_004bd720, (void *)Title_task_main);
            break;
        }
        sleep(&DAT_004bd720, 1);
    }
}

#endif
