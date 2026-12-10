// Recovered from c_title_task.cpp: move_opmovie at 0x13e6b0, 672 bytes.
// classTITLE_TASK::move_opmovie; pre-increment indexes in the subtitle walk

#ifndef RECOVERED_MOVE_OPMOVIE_CPP
#define RECOVERED_MOVE_OPMOVIE_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int prio);
};

class classTASK {
public:
    void kill(unsigned char no);
    void execute(unsigned char no, void *func);
    void sleep(unsigned char cnt);
    unsigned int status(unsigned int no);
};

class classMESSAGE {
public:
    void set(short id, unsigned char flag, unsigned int attr);
};

struct classCONFIGDATA {
    unsigned char _pad_0[15];
    unsigned char mMess_type;       // +0xf
};

struct MOVIE_WORK {
    unsigned char _pad_0[0x90];
    int mFrame;                     // +0x90
};

class classTITLE_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    void move_opmovie(void);
};

extern classFADE_TASK DAT_00503b40;
extern classTASK DAT_004bd720;
extern classMESSAGE Message;
extern classCONFIGDATA Configdata;
extern MOVIE_WORK *DAT_004be2d4;
extern short DAT_00428370[];
extern short DAT_004f5742;
extern int DAT_004f579c;
extern unsigned char DAT_004be2da;
extern short DAT_005558e8;
extern unsigned char DAT_0053e080;
extern short DAT_0053e444;
extern unsigned short DAT_004be2dc;
extern unsigned short DAT_004698e0;

extern "C" void secall_clear(int);
extern "C" unsigned int fade_check(classFADE_TASK *);
void Movie_task_main(void);
void Bgm_task_main(void);

void classTITLE_TASK::move_opmovie(void)
{
    int idx = 0;
    int timer = 0;

    switch (mRno2) {
    case 0:
        mRno2++;
        DAT_00503b40.fade_in(1, 0, 0, 255, 0xfffffd);
    case 1:
        secall_clear(1);
        mRno2++;
        DAT_004be2da = 0;
        DAT_005558e8 = 0;
        DAT_0053e080 = 0;
        DAT_0053e444 = 0;
        DAT_004be2dc = DAT_004698e0;
        DAT_004bd720.kill(4);
        DAT_004bd720.execute(4, (void *)Movie_task_main);
    case 2:
        mRno2++;
        DAT_004bd720.sleep(3);
        while (DAT_004bd720.status(4)) {
            if (DAT_00428370[idx] >= 0) {
                if (timer == 0) {
                    if (DAT_00428370[idx] < DAT_004be2d4->mFrame) {
                        timer = DAT_00428370[++idx] * 2;
                        Message.set(DAT_00428370[++idx], Configdata.mMess_type ? 4 : 1, 0);
                    }
                } else if (--timer <= 0) {
                    timer = 0;
                    idx++;
                    if (DAT_004f5742) {
                        DAT_004f579c = 1;
                    }
                }
            }
            DAT_004bd720.sleep(1);
        }
        if (DAT_004f5742) {
            DAT_004f579c = 1;
        }
        break;
    case 3:
        mRno2++;
        break;
    case 4:
        if (!fade_check(&DAT_00503b40)) {
            mRno0 = 1;
            mRno1 = 1;
            mRno2 = 0;
            mRno3 = 0;
            DAT_004bd720.kill(4);
            DAT_004bd720.execute(4, (void *)Bgm_task_main);
        }
        break;
    }
}

#endif
