// Recovered from em2e.cpp: em2e_run_sub at 0x375470, 824 bytes.

// Recovered from em2e.cpp: em2e_run_sub at 0x375470, 824 bytes.
// Runs the enemy toward a target. On the first call it picks a run motion
// (type 0: one of two random runs; type 1: a run that depends on m520) and
// starts it. On later calls it switches to the run once the current motion
// ends. Each call it heads toward the next route point (or tpos when the
// route has none) and returns 1 once within dist of tpos.

#ifndef RECOVERED_EM2E_RUN_SUB_CPP
#define RECOVERED_EM2E_RUN_SUB_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classCHARACTER;
class classWORLD_ROUTE;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x2a];
    unsigned char mStep;            // +0x2a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[768];
    int m520;                       // +0x520
    unsigned char _pad_524[1148];
    unsigned char mFree[0x40];      // +0x9a0
};

extern classWORLD_ROUTE DAT_00526f50;
extern "C" unsigned int DAT_004ec270;

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int route_dst_pos_calc(classWORLD_ROUTE *, float *, int, float *, int, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

unsigned char em2e_run_sub(classEMNPC_EX * pEm, float * tpos, float dist, unsigned char type)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree = (EM2E_FREE *)pEm->mFree;
    unsigned short motion;
    short rate;
    short tgt_dir;

    pEm->mCondition |= 0xa;
    switch (pFree->mStep) {
    case 0:
        switch (type) {
        case 0: {
            com_wep_ex_motion_set(pEm, 4, 111);
            unsigned int seed = DAT_004ec270;
            unsigned int rng = ((seed << 1) + (seed >> 31) + 1) ^ 0x873ca9e5;
            DAT_004ec270 = rng;
            if (rng % 3) {
                motion = 16;
            } else {
                motion = 17;
            }
            rate = 288;
            break;
        }
        case 1:
            com_wep_ex_motion_set(pEm, 4, 96);
            if (pEm->m520) {
                motion = 49;
            } else {
                motion = 1;
            }
            rate = 256;
            break;
        }
        pEm->mpMotion->set(motion | 0xa00, 64);
        frame_add_set(pEm->mpMotion, rate, 0);
        pFree->mStep++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 4, 111);
            switch (type) {
            case 0: {
                unsigned int seed = DAT_004ec270;
                unsigned int rng = ((seed << 1) + (seed >> 31) + 1) ^ 0x873ca9e5;
                DAT_004ec270 = rng;
                if (rng % 3) {
                    motion = 16;
                } else {
                    motion = 17;
                }
                rate = 288;
                break;
            }
            case 1:
                com_wep_ex_motion_set(pEm, 4, 96);
                if (pEm->m520) {
                    motion = 49;
                } else {
                    motion = 1;
                }
                rate = 256;
                break;
            }
            pEm->mpMotion->set(motion | 0xa00, 64);
            frame_add_set(pEm->mpMotion, rate, 0);
        }
        break;
    }
    if (route_dst_pos_calc(&DAT_00526f50, pos, -1, pEm->mPos, -1, tpos) < 0) {
        sceVu0CopyVector(pos, tpos);
    }
    tgt_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pos[0], pos[2]);
    Dir_move(&pEm->mAng_y, tgt_dir, 40);
    if (sqrtf((tpos[2] - pEm->mPos[2]) * (tpos[2] - pEm->mPos[2])
            + (tpos[0] - pEm->mPos[0]) * (tpos[0] - pEm->mPos[0])) <= dist) {
        return 1;
    }
    return 0;
}

#endif
