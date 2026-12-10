// Recovered from c_gameover_task.cpp: task_move at 0x2f6d00, 952 bytes.
// big10 clean C

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

// classGAMEOVER_TASK::task_move at 0x2f6d00: the game over task's steps:
// start, menu, continue load, retry, the direction, and the demo exit.

class classTASK;
class classSAVEDATA;
class classSAVEDATA2;
class classENEMY_MAN;
class classWEAPON_MAN;
class classWORLD_ROUTE;
class classFADE_TASK;

class classGAMEOVER_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[10];
    short m0e;                      // +0xe
    void task_move(void);
    void move_main(void);
    void move_direct(void);
};

extern classTASK DAT_004bd720;
extern char DAT_00552f60;
extern char DAT_00551c00;
extern char DAT_004e7ce0;
extern char DAT_005558d0;
extern char DAT_00526f50;
extern char DAT_00503b40;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004be318;
extern unsigned char DAT_004be307;
extern unsigned char DAT_00507ec7;
extern short DAT_005539cc;
extern unsigned int DAT_004ea170[5];
extern unsigned int DAT_004ea184[5];

#define FADE ((classFADE_TASK *)&DAT_00503b40)

extern "C" void chain(classTASK *, void *);
extern "C" void sevol_clear(void);
extern "C" void Load_ContinueData(classSAVEDATA *);
extern "C" void world_init(classENEMY_MAN *);
extern "C" void FUN_00308930(classWEAPON_MAN *);
extern "C" void all_area_resume(classWORLD_ROUTE *);
extern "C" void gain_career(classSAVEDATA2 *, int, int);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void Battle_select_task_main(void);
extern "C" void Title_task_main(void);
extern "C" void Game_main(void);
extern "C" void Demo01_task_main(void);

static inline void task_exit(classGAMEOVER_TASK *pTask)
{
    sevol_clear();
    pTask->mRno0 = 0;
    pTask->mRno1 = 0;
    pTask->mRno2 = 0;
    pTask->mRno3 = 0;
    pTask->m0e = 0;
    DAT_004ea14b = 0;
    if (DAT_004be318 == 6) {
        chain(&DAT_004bd720, (void *)Battle_select_task_main);
    } else {
        chain(&DAT_004bd720, (void *)Title_task_main);
    }
}

void classGAMEOVER_TASK::task_move(void)
{
    int i;

    switch (mRno1) {
    case 0:
        mRno1 = 1;
        m0e = 0;
        DAT_004ea14b = 0;
        break;
    case 1:
        move_main();
        break;
    case 2:
        task_exit(this);
        break;
    case 3:
        Load_ContinueData((classSAVEDATA *)&DAT_00552f60);
        world_init((classENEMY_MAN *)&DAT_004e7ce0);
        FUN_00308930((classWEAPON_MAN *)&DAT_005558d0);
        all_area_resume((classWORLD_ROUTE *)&DAT_00526f50);
        sevol_clear();
        DAT_00507ec7 = 0;
        if (DAT_005539cc < 0) {
            task_exit(this);
        } else {
            DAT_004be307 = 1;
            gain_career((classSAVEDATA2 *)&DAT_00551c00, 6, 1);
            DAT_004ea14b = 0;
            for (i = 0; i < 5; i++) {
                DAT_004ea184[i] = 0;
                DAT_004ea170[i] = 0;
            }
            chain(&DAT_004bd720, (void *)Game_main);
        }
        break;
    case 4:
        task_exit(this);
        break;
    case 5:
        move_direct();
        break;
    case 6:
        switch (mRno2) {
        case 0:
            mRno2 = 1;
            fade_out(FADE, 30, 0xffffff, 0, 255, 0xfffffd);
            break;
        case 1:
            if (fade_check(FADE)) break;
            fade_in(FADE, 30, 0xffffff, 0, 255, 0xfffffd);
            mRno0 = 0;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            m0e = 0;
            DAT_004ea14b = 0;
            for (i = 0; i < 5; i++) {
                DAT_004ea184[i] = 0;
                DAT_004ea170[i] = 0;
            }
            chain(&DAT_004bd720, (void *)Demo01_task_main);
            break;
        }
        break;
    }
}

#endif
