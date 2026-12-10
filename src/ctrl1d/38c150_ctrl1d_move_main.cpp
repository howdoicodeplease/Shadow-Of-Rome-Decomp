// Recovered from ctrl1d.cpp: ctrl1d_move_main at 0x38c150, 284 bytes.
// small thread: ctrl1d_move_main

#ifndef RECOVERED_CTRL1D_MOVE_MAIN_CPP
#define RECOVERED_CTRL1D_MOVE_MAIN_CPP

// ctrl1d_move_main  0x38c150  (284 bytes)  from ctrl1d.cpp
// Controller 1d main step: resets its hit, runs the wait / chase / honey
// step, then arms hit slot 1 (slot 0 off) with its attack attributes and
// plays the buzz sound.

struct HIT_WORK {
    unsigned char mFlag;      // +0x0
    unsigned char _pad_1[0x68 - 0x1];
    unsigned short mDamage;   // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;      // +0x70
    unsigned char _pad_78[0xb0 - 0x78];
    unsigned long mAttr2;     // +0xb0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
    void prepare(void);
    void all_param_clear(void);
};

class classCTRL {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2; // +0x16
    unsigned char _pad_17[0x90 - 0x17];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classHIT mHit; // +0x384
};

void ctrl1d_move_wait(classCTRL *p);
void ctrl1d_move_chase(classCTRL *p);
void ctrl1d_move_honey(classCTRL *p);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void ctrl1d_move_main(classCTRL *p)
{
    p->mHit.prepare();
    p->mHit.get_hit_work_adr(0);
    switch (p->mRno2) {
    case 0:
        ctrl1d_move_wait(p);
        break;
    case 1:
        ctrl1d_move_chase(p);
        break;
    case 2:
        ctrl1d_move_honey(p);
        break;
    }
    p->mHit.get_hit_work_adr(0)->mFlag = 0;
    p->mHit.get_hit_work_adr(1)->mFlag = 1;
    p->mHit.get_hit_work_adr(1)->mDamage = 0;
    p->mHit.get_hit_work_adr(1)->mAttr = 0x10000010000;
    p->mHit.get_hit_work_adr(1)->mAttr2 = 4;
    p->mHit.all_param_clear();
    se_call(0x110c00, (unsigned int)p, p->mPos, 4, 0, 0);
}

#endif
