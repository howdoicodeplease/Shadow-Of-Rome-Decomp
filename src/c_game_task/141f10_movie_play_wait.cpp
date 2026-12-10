// Recovered from c_game_task.cpp: movie_play_wait at 0x141f10, 620 bytes.
// group2: task status/suspend/execute sequence

#ifndef RECOVERED_MOVIE_PLAY_WAIT_CPP
#define RECOVERED_MOVIE_PLAY_WAIT_CPP

class classTASK {
public:
    unsigned int status(unsigned int no);
    void signal(unsigned int no);
    void suspend(unsigned int no);
    void kill(unsigned char no);
    void sleep(unsigned char cnt);
    void execute(unsigned char no, void *func);
};

class classBGM_TASK {
public:
    int bgm_play_ck_all();
    void bgm_play_end_all(unsigned char mode, float time);
};

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classGAME_TASK {
public:
    static void movie_play_wait();
};

void secall_clear(unsigned char);
void Movie_task_main();
void Bgm_task_main();

extern classTASK DAT_004bd720;
extern classBGM_TASK DAT_00555680;
extern classFADE_TASK DAT_00503b40;
extern short DAT_004be2de;
extern short DAT_004be2dc;
extern unsigned short DAT_004698e0;
extern short DAT_005558e8;

void classGAME_TASK::movie_play_wait()
{
    if (DAT_004be2de < 0) return;
    secall_clear(1);
    DAT_004be2dc = DAT_004698e0;
    DAT_005558e8 = DAT_004be2de;
    if (DAT_00555680.bgm_play_ck_all()) {
        DAT_00555680.bgm_play_end_all(1, 0.5f);
        while (DAT_00555680.bgm_play_ck_all()) {
            DAT_004bd720.sleep(1);
        }
    }
    if (DAT_004bd720.status(0)) DAT_004bd720.suspend(0);
    if (DAT_004bd720.status(2)) DAT_004bd720.suspend(2);
    if (DAT_004bd720.status(3)) DAT_004bd720.suspend(3);
    DAT_004bd720.kill(4);
    DAT_004bd720.execute(4, (void *)Movie_task_main);
    while (DAT_004bd720.status(4)) {
        DAT_004bd720.sleep(1);
    }
    DAT_004bd720.kill(4);
    DAT_004bd720.execute(4, (void *)Bgm_task_main);
    if (DAT_004bd720.status(0) != 64) DAT_004bd720.signal(0);
    if (DAT_004bd720.status(2) != 64) DAT_004bd720.signal(2);
    if (DAT_004bd720.status(3) != 64) DAT_004bd720.signal(3);
    DAT_00503b40.fade_out(1, 0, 0, 255, 0xfffffd);
    DAT_004bd720.sleep(1);
}

#endif
