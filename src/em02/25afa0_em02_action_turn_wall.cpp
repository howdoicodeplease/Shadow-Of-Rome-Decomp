// Recovered from em02.cpp: em02_action_turn_wall at 0x25afa0, 412 bytes.
// em02 turn wall

// Recovered from em02.cpp: em02_action_turn_wall at 0x25afa0, 412 bytes.
// Enemy 02 turns to face the nearest wall. Step 0 ends the action at once if
// no wall direction is flagged; otherwise it probes the flagged directions
// (every other bit of the controller's wall mask), keeps the wall point
// closest to the enemy, and starts the turn motion. Step 1 turns toward that
// point and, once facing it, settles the motion and ends the action.

#ifndef RECOVERED_EM02_ACTION_TURN_WALL_CPP
#define RECOVERED_EM02_ACTION_TURN_WALL_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int no, unsigned int blend);

    void frame_add_set(int add, unsigned int work_attr);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x138];
    classMOTION_SPLINE *mpMotion;   // +0x21c
};

class classCHARACTER : public classOBJ_MODEL {
public:
    void com_wep_motion_set(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    int around_wall_pos_get_main(float *pos, int jnt, int dir, float rad, int get_dir);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x5d4];
    unsigned int mWall_flag;        // +0x5d4
    unsigned char _pad_5d8[0x59];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x34];
    short mTurn_spd;                // +0x666
    unsigned char _pad_668[0x4f8];
    sceVu0FVECTOR mWall_pos;        // +0xb60
};

void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
float Vu0_distance(float *v0, float *v1);
short Dir_get(float x0, float z0, float x1, float z1);
int Dir_move(short *pDir, short target, short spd);

void em02_action_turn_wall(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    sceVu0FVECTOR ispos;
    int i;
    float min_dis;
    float dis;
    short dir;

    min_dis = 3.4028235e38f;
    pEm->mCondition |= 2;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pCtrl->mWall_flag == 0) {
            Human_action_end(pEm, pCtrl);
            break;
        }
        for (i = 0; i <= 6; i += 2) {
            if (pCtrl->mWall_flag & (1 << i)) {
                if (pEm->around_wall_pos_get_main(ispos, 0, 0, 200.0f, i)) {
                    dis = Vu0_distance((*pEm->mpMat)[3], ispos);
                    if (!(min_dis <= dis)) {
                        sceVu0CopyVector(pCtrl->mWall_pos, ispos);
                        min_dis = dis;
                    }
                }
            }
        }
        pEm->com_wep_motion_set();
        pEm->mpMotion->motion_set(2562, 0);
        pCtrl->mTask_rno1++;
    case 1:
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pCtrl->mWall_pos[0], pCtrl->mWall_pos[2]);
        if (Dir_move(&pEm->mDir_y, dir, pCtrl->mTurn_spd) == 0) {
            pEm->mpMotion->frame_add_set(0, 0);
            pCtrl->mTask_rno1++;
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
}

#endif
