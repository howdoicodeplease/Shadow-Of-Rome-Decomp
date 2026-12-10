// Recovered from c_gameover_task.cpp: Gameover_task_main at 0x2f72b0, 312 bytes.
// Gameover_task_main

#ifndef RECOVERED_GAMEOVER_TASK_MAIN_CPP
#define RECOVERED_GAMEOVER_TASK_MAIN_CPP

// Gameover_task_main at 0x2f72b0 (312 bytes, c_gameover_task.cpp).

class classHEAP;
class classTASK;

class classGAMEOVER_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    unsigned char _pad_4[4];
    void * mpBuf;              // +0x8
};

extern classGAMEOVER_TASK Gameover_task;
extern unsigned char DAT_004bd6c0[];
extern classTASK DAT_004bd720;
extern unsigned int DAT_004ea170[5];
extern unsigned int DAT_004ea184[5];

extern "C" void task_init(classGAMEOVER_TASK *);
extern "C" void task_move(classGAMEOVER_TASK *);
extern "C" void free(classHEAP *, void *);
extern "C" void chain(classTASK *, void *);
extern "C" void sleep(classTASK *, unsigned char);
extern "C" void Title_task_main(void);

void Gameover_task_main(void)
{
    Gameover_task.mRno0 = 0;
    Gameover_task.mRno1 = 0;
    Gameover_task.mRno2 = 0;
    Gameover_task.mRno3 = 0;
    for (;;) {
        switch (Gameover_task.mRno0) {
        case 0:
            task_init(&Gameover_task);
            break;
        case 1:
            task_move(&Gameover_task);
            break;
        default:
            Gameover_task.mRno0 = 0;
            Gameover_task.mRno1 = 0;
            Gameover_task.mRno2 = 0;
            Gameover_task.mRno3 = 0;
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
            if (Gameover_task.mpBuf)
                free((classHEAP *)DAT_004bd6c0, Gameover_task.mpBuf);
            chain(&DAT_004bd720, (void *)Title_task_main);
            break;
        }
        sleep(&DAT_004bd720, 1);
    }
}

#endif
