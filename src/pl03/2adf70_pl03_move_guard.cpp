// Recovered from pl03.cpp: pl03_move_guard at 0x2adf70, 1104 bytes.
// fable2 clean C

// Recovered from pl03.cpp: pl03_move_guard at 0x2adf70, 1104 bytes.
// Guard of pl03: raise the guard to the side the target is on, hold it with
// the blend rate following the angle to the target, then lower it again.

#ifndef RECOVERED_PL03_MOVE_GUARD_CPP
#define RECOVERED_PL03_MOVE_GUARD_CPP

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classTGT {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                         // +0x90
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;                   // +0x014
    unsigned char mRno1;                   // +0x015
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    int m240;                              // +0x240
    unsigned char _pad_244[0x4c9 - 0x244];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[0x510 - 0x4ca];
    float mGuard_rate;                     // +0x510
    classTGT * mpTarget;                   // +0x514
};

extern unsigned int DAT_005233a4;

extern "C" signed char guard_flag_get(classPLAYER *);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void com_motion_rate_set(classPLAYER *, float, unsigned int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline int pl03_ck_b(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL)
        return 0;
    if (pPl->mpTarget)
        return 1;
    return 0;
}

static inline void pl03_guard_rate_set(classPLAYER *pPl, short diff)
{
    short a;

    a = ABS(diff);
    if (a < 512) {
        a = 512;
    }
    if (a > 1536) {
        a = 1536;
    }
    a -= 512;
    pPl->mGuard_rate = (float)ABS(a) / 1024.0f;
    com_motion_rate_set(pPl, pPl->mGuard_rate, 2);
}

unsigned int pl03_move_guard(classPLAYER *pPl)
{
    int dir;
    int diff;

    DAT_005233a4 = 0;
    pPl->mGuard_flag = guard_flag_get(pPl);
    if (pPl->mpTarget) {
        dir = (short)Dir_get(pPl->mPos[0], pPl->mPos[2], pPl->mpTarget->mPos[0], pPl->mpTarget->mPos[2]);
    }
    else {
        dir = pPl->mDir_y;
    }
    diff = Dir_diff_get(pPl->mDir_y, dir);
    switch (pPl->mRno2) {
    case 0:
        if (diff < 0) {
            pPl->mpMotion->set(108, 80);
            pPl->mpMotion->set(109, 1042);
        }
        else {
            pPl->mpMotion->set(110, 80);
            pPl->mpMotion->set(111, 1042);
        }
        pPl->mRno2++;
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            if (diff < 0) {
                pPl->mpMotion->set(96, 80);
                pPl->mpMotion->set(97, 1042);
            }
            else {
                pPl->mpMotion->set(98, 80);
                pPl->mpMotion->set(99, 1042);
            }
            pPl->mRno2++;
        }
    case 2:
        pl03_guard_rate_set(pPl, diff);
        break;
    case 3:
        if (diff < 0) {
            pPl->mpMotion->set(0xfff006c, 0x400c0);
            pPl->mpMotion->set(0xfff006d, 0x40482);
        }
        else {
            pPl->mpMotion->set(0xfff006e, 0x400c0);
            pPl->mpMotion->set(0xfff006f, 0x40482);
        }
        pPl->mRno2++;
    case 4:
        pl03_guard_rate_set(pPl, diff);
        if (pPl->mpMotion->end_check(0)) {
            if (pl03_ck_b(pPl)) {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3001900;
            }
            else {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0;
            }
        }
        break;
    }
    pPl->m240 = 0;
    pPl->mCondition |= 0x20000040;
    return 0;
}

#endif
