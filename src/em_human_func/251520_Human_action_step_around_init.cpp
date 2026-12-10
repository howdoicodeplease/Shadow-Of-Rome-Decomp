// Recovered from em_human_func.cpp: Human_action_step_around_init at 0x251520, 304 bytes.
// group3 clean C

#ifndef RECOVERED_HUMAN_ACTION_STEP_AROUND_INIT_CPP
#define RECOVERED_HUMAN_ACTION_STEP_AROUND_INIT_CPP

#include "include/vu0.h"
class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
};

class classEMNPC_EX : public classCHARACTER {};

struct EM_TASK {
    unsigned char _pad_0[0x39];
    unsigned char mDist_type;      // +0x39
    unsigned char _pad_3a[2];
    int mDir_type;                 // +0x3c
    int mDist;                     // +0x40
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x69c];
    classCHARACTER *mpTarget;      // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EM_TASK *mpTask;               // +0xb54
    unsigned char _pad_b58[0xb68 - 0xb58];
    short mStep_dir;               // +0xb68
    unsigned char _pad_b6a[0xb78 - 0xb6a];
    float mTask_stop_dist;         // +0xb78
};

extern unsigned int DAT_004ec270;
extern "C" float sqrtf(float);

#define RAND_STEP (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void Human_action_step_around_init(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr;

    pChr = pCtrl->mpTarget;
    switch (pCtrl->mpTask->mDist_type) {
    case 0:
        pCtrl->mTask_stop_dist = Vu0IntToFloat(pCtrl->mpTask->mDist);
        break;
    case 1:
        pCtrl->mTask_stop_dist = sqrtf((pEm->mPos[0] - pChr->mPos[0]) * (pEm->mPos[0] - pChr->mPos[0]) +
                                       (pEm->mPos[2] - pChr->mPos[2]) * (pEm->mPos[2] - pChr->mPos[2]));
        break;
    default:
        pCtrl->mTask_stop_dist = 300.0f;
        break;
    }
    switch (pCtrl->mpTask->mDir_type) {
    case 0:
        pCtrl->mStep_dir = 1024;
        break;
    case 1:
        pCtrl->mStep_dir = -1024;
        break;
    case 2:
        pCtrl->mStep_dir = (RAND_STEP & 1) ? 1024 : -1024;
        break;
    default:
        pCtrl->mStep_dir = 1024;
        break;
    }
}

#endif
