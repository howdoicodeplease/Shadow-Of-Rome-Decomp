// Recovered from c_fade_task.cpp: task_move at 0x21e390, 696 bytes.
// classFADE_TASK::task_move; fade_end_check inline; >1 for slti at

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

#include "include/vu0.h"

class classMESSAGE;

class classTASK {
public:
    void chain(void (*func)(void));
    unsigned int status(unsigned int no);
};

struct classCONFIGDATA {
    unsigned char _pad_0[4];
    unsigned char mLanguage;        // +0x4
    unsigned char _pad_5[10];
    unsigned char mMess_type;       // +0xf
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
    short mTimer; // +0x18
    unsigned char mKind; // +0x1a
    void task_move(void);
    void fade_trans(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio, unsigned char type);
};

extern classTASK DAT_004bd720;
extern classCONFIGDATA Configdata;
extern char Message[];
extern unsigned int DAT_004ea170;
extern unsigned char DAT_004ea14b;

void Fade_task_main(void);

extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

inline int fade_end_check(classFADE_TASK *p)
{
    if (!DAT_004bd720.status(3)) {
        return 0;
    }
    if (!(p->mFade_attr & 1)) {
        return 0;
    }
    if (p->mFade_attr & 2) {
        return 0;
    }
    return 1;
}

void classFADE_TASK::task_move(void)
{
    unsigned int ot_prio;
    sceVu0IVECTOR size;
    short x;
    unsigned char alpha;

    ot_prio = 5;
    if (!(DAT_004ea170 & 0x20000)) {
        if (mFade_attr & 0x20) {
            mFade_attr &= ~0x20;
            DAT_004bd720.chain(Fade_task_main);
        }
        if (mFade_timer != 0) {
            mFade_timer--;
        } else {
            mFade_attr |= 2;
        }
    }
    if (!fade_end_check(this)) {
        if (!(mFade_attr & 4)) {
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
        } else if (mFade_attr & 0x100000) {
            if (mFade_attr & 0x40000) {
                mFade_attr &= ~0x40000;
            }
            mTimer++;
            if (mTimer > 1) {
                x = 472;
                ot_prio = 3;
                get_print_size((classMESSAGE *)Message, size, 748, MESS_FLAG, COL(204, 221) | 0x2000);
                x -= size[2];
                mess_print((classMESSAGE *)Message, 745 + ((mTimer >> 5) & 3), MESS_FLAG, x, 400,
                           COL(204, 221) | 0x2e00, 0xfffffe, 96);
            }
            DAT_004ea14b = 0;
        }
    }
    if (mFade_attr & 4) {
        alpha = 128 - (mFade_timer << 7) / mFade_timer_max;
    } else {
        alpha = (mFade_timer << 7) / mFade_timer_max;
    }
    fade_trans(mFade_rgba & 0xffffff, alpha, mFade_prio, ot_prio, mKind);
}

#endif
