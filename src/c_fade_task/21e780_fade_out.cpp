// Recovered from c_fade_task.cpp: fade_out at 0x21e780, 352 bytes.
// fade_out, from fade_in

// classFADE_TASK::fade_out at 0x21e780, 352 bytes.

#ifndef RECOVERED_FADE_OUT_CPP
#define RECOVERED_FADE_OUT_CPP

class classTASK {
public:
    unsigned int status(unsigned int id);
    void execute(unsigned char id, void *entry);
};

class classFADE_TASK {
public:
    unsigned char mRno0; // +0x0
    unsigned char mRno1; // +0x1
    unsigned char mRno2; // +0x2
    unsigned char mRno3; // +0x3
    unsigned char _pad_4[4];
    unsigned int mFade_attr; // +0x8
    unsigned int mFade_rgba; // +0xc
    unsigned int mFade_prio; // +0x10
    short mFade_timer; // +0x14
    short mFade_timer_max; // +0x16
    short mTimer16; // +0x18
    unsigned char mKind; // +0x1a
    int fade_out(unsigned short timer, unsigned int rgba, unsigned int fade_attr, unsigned char kind, unsigned int z_prio);
};

extern classTASK DAT_004bd720;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004ea14b;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern "C" void Fade_task_main(void);

int classFADE_TASK::fade_out(unsigned short timer, unsigned int rgba, unsigned int fade_attr, unsigned char kind, unsigned int z_prio)
{
    int ret;

    if ((mFade_attr & 5) == 5) {
        return 1;
    }
    if (kind < 7) {
        mKind = kind;
    } else if (DAT_004ea16c & 0x40000000) {
        mKind = 0;
    } else {
        mKind = 1;
    }
    DAT_004ea16c |= 0x20000000;
    mFade_attr = fade_attr | 0xd;
    mFade_rgba = rgba;
    mFade_timer = timer;
    mFade_timer_max = timer;
    mFade_prio = z_prio;
    mTimer16 = 0;
    if (timer == 0) {
        mFade_timer_max = 1;
    }
    if (fade_attr & 0x40000) {
        DAT_004ea14b = 1;
    }
    if (fade_attr & 0x80000) {
        DAT_004ea188 |= 0xff618000;
        DAT_004ea184 |= 0xff618000;
    }
    if (!DAT_004bd720.status(3)) {
        ret = 1;
        DAT_004bd720.execute(3, (void *)Fade_task_main);
    } else {
        ret = 1;
    }
    return ret;
}

#endif
