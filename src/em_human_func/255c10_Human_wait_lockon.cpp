// Recovered from em_human_func.cpp: Human_wait_lockon at 0x255c10, 412 bytes.
// group3 clean C

#ifndef RECOVERED_HUMAN_WAIT_LOCKON_CPP
#define RECOVERED_HUMAN_WAIT_LOCKON_CPP

// Human_wait_lockon  0x255c10  (412 bytes)  from em_human_func.cpp
// Human enemy waits facing its task destination: sets the wait motion and
// waits until it roughly faces the target; when it does not, plays the
// turn motion for the wait type and turns until facing it again.

#include "include/vu0.h"

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
};

struct EM_MOVE_INFO {
    unsigned char mWait_type;       // +0x0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x633];
    unsigned char mTask_rno3;       // +0x633
    unsigned char _pad_634[0xb54 - 0x634];
    EM_MOVE_INFO *mpInfo;           // +0xb54
    unsigned char _pad_b58[0xba6 - 0xb58];
    short mTurn_spd;                // +0xba6
    int com_task_dst_pos_calc(float *pos);
};

void Human_wait_type_set(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
int Dir_get(float x0, float z0, float x1, float z1);
int Dir_ck(short dir, short tdir, short range);
int Dir_move(short *pDir, short tdir, short spd);


void Human_wait_lockon(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    sceVu0FVECTOR tg_pos;

    switch (pCtrl->com_task_dst_pos_calc(tg_pos)) {
    default:
        return;
    case 1:
        switch (pCtrl->mTask_rno3) {
        case 0:
            Human_wait_type_set(pEm, pCtrl);
            pCtrl->mTask_rno3++;
        case 1:
            if (Dir_ck(pEm->mDir_y, Dir_get(pEm->mPos[0], pEm->mPos[2], tg_pos[0], tg_pos[2]), 512))
                pCtrl->mTask_rno3 = 2;
            break;
        case 2:
            switch (pCtrl->mpInfo->mWait_type & 0x7f) {
            case 0:
            case 3:
            case 4:
                Human_motion_set(pEm, 1, 10, 0);
                break;
            case 1:
            case 2:
                Human_motion_set(pEm, 11, 10, 0);
                break;
            }
            pCtrl->mTask_rno3++;
        case 3:
            if (!Dir_move(&pEm->mDir_y, Dir_get(pEm->mPos[0], pEm->mPos[2], tg_pos[0], tg_pos[2]), pCtrl->mTurn_spd))
                pCtrl->mTask_rno3 = 0;
            break;
        }
        break;
    }
}

#endif
