// Recovered from c_control.cpp: ctrl_init at 0x298fb0, 264 bytes.

// Recovered from c_control.cpp: classCTRL::ctrl_init at 0x298fb0, 264 bytes.
// Initialises a controller: marks it alive, clears its speed, picks the
// program and quit routines for its id, and unless the system is paused
// (or the controller runs through a pause) ages its condition flags, saves
// the position, runs the program once and registers its hit volume.

#ifndef RECOVERED_CTRL_INIT_CPP
#define RECOVERED_CTRL_INIT_CPP

#include "include/vu0.h"

class classHIT {
public:
    unsigned char mDummy;
};

class classHIT_MAN {
public:
    int hit_entry(classHIT *);
};

class classCTRL;
typedef void (*CTRL_PROG)(classCTRL *);

struct CTRL_PROG_TBL {
    CTRL_PROG mpProg;
    CTRL_PROG mpQuit;
};

class classCTRL {
public:
    unsigned char mBe_flag; // +0x0
    unsigned char _pad_1[1];
    unsigned char mId; // +0x2
    unsigned char _pad_3[3];
    unsigned short mWork_status; // +0x6
    unsigned char _pad_8[24];
    unsigned long mCondition; // +0x20
    unsigned long mCondition_old; // +0x28
    unsigned long mCondition2; // +0x30
    unsigned long mCondition2_old; // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    sceVu0FVECTOR mPos; // +0x90
    sceVu0FVECTOR mOld_pos; // +0xa0
    unsigned char _pad_b0[0x240 - 0xb0];
    float mSpd_x; // +0x240
    float mSpd_y; // +0x244
    float mSpd_z; // +0x248
    unsigned char _pad_24c[0x384 - 0x24c];
    classHIT mHit; // +0x384
    unsigned char _pad_385[0x39c - 0x385];
    CTRL_PROG mpProg_adr; // +0x39c
    CTRL_PROG mpQuit_prog_adr; // +0x3a0

    void ctrl_init(void);
};

extern CTRL_PROG_TBL DAT_00459e50[];
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea180;
extern classHIT_MAN Hit_man __attribute__((section(".sdata")));

void classCTRL::ctrl_init(void)
{
    mBe_flag = 5;
    mSpd_x = 0.0f;
    mSpd_y = 0.0f;
    mSpd_z = 0.0f;
    mpProg_adr = DAT_00459e50[mId].mpProg;
    mpQuit_prog_adr = DAT_00459e50[mId].mpQuit;
    if (DAT_004ea180 & 0x200000) {
        return;
    }
    if ((DAT_004ea170 & 0x200000) && !(mWork_status & 0x100)) {
        return;
    }
    mCondition_old = mCondition;
    mCondition = 0;
    mCondition2_old = mCondition2;
    mCondition2 = 0;
    sceVu0CopyVector(mOld_pos, mPos);
    if ((mBe_flag & 1) && mpProg_adr != 0) {
        mpProg_adr(this);
    }
    Hit_man.hit_entry(&mHit);
}

#endif
