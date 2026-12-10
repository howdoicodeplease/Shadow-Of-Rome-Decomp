// Recovered from c_movie_task.cpp: Movie_task_main at 0x309850, 280 bytes.
// exact; Fade_task_main pattern

#ifndef RECOVERED_MOVIE_TASK_MAIN_CPP
#define RECOVERED_MOVIE_TASK_MAIN_CPP

// Movie_task_main (0x309850): the movie task loop.

class classTASK {
public:
    void exit();
    void sleep(unsigned char);
};

class classMOVIE_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;

    void task_init();
    void task_move();
    void task_move_wait();
};

extern classMOVIE_TASK Movie_task;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern classTASK DAT_004bd720;

void Movie_task_main(void)
{
    Movie_task.mRno0 = 0;
    Movie_task.mRno1 = 0;
    Movie_task.mRno2 = 0;
    Movie_task.mRno3 = 0;
    while (1) {
        switch (Movie_task.mRno0) {
        case 0:
            Movie_task.task_init();
            break;
        case 1:
            Movie_task.task_move();
            break;
        case 2:
            Movie_task.task_move_wait();
            break;
        default:
            Movie_task.mRno0 = 0;
            Movie_task.mRno1 = 0;
            Movie_task.mRno2 = 0;
            Movie_task.mRno3 = 0;
            DAT_004ea16c &= ~0x20000;
            DAT_004ea168 &= ~0x1000;
            DAT_004bd720.exit();
            break;
        }
        DAT_004bd720.sleep(1);
    }
}

#endif
