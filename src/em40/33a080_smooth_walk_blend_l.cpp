// Recovered from em40.cpp: smooth_walk_blend_l at 0x33a080, 376 bytes.
// group1 clean C

#ifndef RECOVERED_SMOOTH_WALK_BLEND_L_CPP
#define RECOVERED_SMOOTH_WALK_BLEND_L_CPP

// Recovered from em40.cpp: smooth_walk_blend_l at 0x33a080, 376 bytes.
// Blends the walk into a left turn: keeps the walk phase if already
// walking, layers turn motion 5 on track 2 and weights it by the turn size.

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x750 - 0x220];
    short m750;                     // +0x750
};

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_motion_rate_set(classEMNPC_EX *, float, unsigned int);

static inline float walk_rate(int a, int b) { return Vu0IntToFloat(a) / Vu0IntToFloat(b); }
void smooth_walk_blend_l(classEMNPC_EX *pEm, short turn_dir)
{
    int frame;
    int frame2;
    int blend;

    motion_adj_neck_dir(pEm, -1);
    pEm->m750 = 3;
    if ((unsigned char)motion_no_get(pEm->mpMotion, 0) == 1) {
        frame = frame_no_get(pEm->mpMotion, 0) % 90;
        frame2 = frame_no_get(pEm->mpMotion, 0) % 90 - 44;
        blend = 5;
    } else {
        frame = 44;
        frame2 = 0;
        blend = 10;
    }
    pEm->mpMotion->frame_add_set((blend << 8) | 1 | (frame << 16), 64);
    pEm->mpMotion->frame_add_set((frame2 << 16) | 5, 0x402);
    turn_dir = turn_dir < 0 ? -turn_dir : turn_dir;
    if (turn_dir > 0x400) {
        turn_dir = 0x400;
    }
    com_motion_rate_set(pEm, walk_rate(turn_dir, 0x400), 2);
    pEm->mpMotion->v1(2);
}

#endif
