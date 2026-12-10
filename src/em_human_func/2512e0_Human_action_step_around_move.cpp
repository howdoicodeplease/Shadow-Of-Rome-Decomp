// Recovered from em_human_func.cpp: Human_action_step_around_move at 0x2512e0, 572 bytes.
// group3 clean C

#ifndef RECOVERED_HUMAN_ACTION_STEP_AROUND_MOVE_CPP
#define RECOVERED_HUMAN_ACTION_STEP_AROUND_MOVE_CPP

#include "include/vu0.h"
class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x4c4 - 0xb4];
    int mScr_adj_flag;             // +0x4c4
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x69c];
    classCHARACTER *mpTarget;      // +0x69c
    unsigned char _pad_6a0[0xb68 - 0x6a0];
    short mStep_dir;               // +0xb68
    unsigned char _pad_b6a[0xb78 - 0xb6a];
    float mTask_stop_dist;         // +0xb78
};

extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

extern "C" float sqrtf(float);

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

void Human_action_step_around_move(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr;
    short tgdir;
    short adj_dir;
    float dis;
    float dd;
    float dd2;
    float f0;

    pChr = pCtrl->mpTarget;
    dis = sqrtf((pEm->mPos[0] - pChr->mPos[0]) * (pEm->mPos[0] - pChr->mPos[0]) +
                (pEm->mPos[2] - pChr->mPos[2]) * (pEm->mPos[2] - pChr->mPos[2]));
    dd = pCtrl->mTask_stop_dist - dis;
    dd2 = FABS(dd);
    if (!(dd2 <= pCtrl->mTask_stop_dist)) {
        dd2 = pCtrl->mTask_stop_dist;
    }
    f0 = dd2 / pCtrl->mTask_stop_dist;
    dis = FABS(dis);
    if (dis > 5.0f) {
        if (dd > 0.0f && !pEm->mScr_adj_flag) {
            adj_dir = (short)Vu0FloatToInt(f0 * (pCtrl->mStep_dir > 0 ? -512.0f : 512.0f));
        } else {
            adj_dir = (short)Vu0FloatToInt(f0 * (pCtrl->mStep_dir > 0 ? 512.0f : -512.0f));
        }
    }
    dd = FABS(dd);
    if (dd > 5.0f) {
        Dir_move(&pEm->mDir_y, adj_dir + Dir_get(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]), 128);
    } else {
        tgdir = Dir_get(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]);
        Dir_move(&pEm->mDir_y, tgdir, 128);
    }
}

#endif
