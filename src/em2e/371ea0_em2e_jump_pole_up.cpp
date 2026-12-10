// Recovered from em2e.cpp: em2e_jump_pole_up at 0x371ea0, 976 bytes.

#ifndef RECOVERED_EM2E_JUMP_POLE_UP_CPP
#define RECOVERED_EM2E_JUMP_POLE_UP_CPP

// Recovered from em2e.cpp: em2e_jump_pole_up at 0x371ea0, 976 bytes.
// Enemy 2e climbs up a pole. Step 0 checks a pole is assigned and starts a
// 250-frame timeout; step 1 runs to the pole and starts the jump motion when
// it arrives; step 2 turns to face the pole; step 3 grabs it at frame 16;
// step 4 holds on from frame 73; step 5 waits out the timer; step 6 waits for
// the motion to end and puts it on top of the pole.

#include "include/vu0.h"

class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int no, unsigned int blend);

    unsigned char _pad_4[0x30];
    unsigned int mFlag;             // +0x34

    unsigned int frame_no_get(unsigned int no);
    void frame_add_set(int frame, unsigned int blend);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char mFlag31;          // +0x31
    unsigned char _pad_32[0x1a];
    unsigned char mHold;            // +0x4c
    signed char mPole_no;           // +0x4d
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    union {
        short mTimer0;              // +0x270
        int mTimer;
    };
    unsigned char _pad_274[0x254];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x270];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x16];
    short mNeck_adj_flag;           // +0x750
    unsigned char _pad_752[0x24e];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_00473280[];
extern classWORK_MAN DAT_004e69e0;

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" unsigned char em2e_run_sub(classEMNPC_EX *, float *, float, unsigned char);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline unsigned char em2e_pole_alive(classOM *pOm)
{
    unsigned char ret = 1;

    if (pOm != 0) {
        if (pOm->mLife <= 0) {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}

void em2e_jump_pole_up(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree;
    classOM * pOm;
    short tgt_dir;

    pFree = &pEm->mFree;
    pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_no]);
    pFree->mFlag31 = 0;
    if (pEm->mRno3 != 0) {
        if (!em2e_pole_alive(pOm)) {
            pFree->mHold = 0;
            pEm->mJump_flag = 0;
            pEm->mEmnpc_rno1 = 1;
            return;
        }
    }
    switch (pEm->mRno3) {
    case 0:
        if (pFree->mPole_no == -1) {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        pFree->mFlag31 = 6;
        pEm->mTimer0 = 250;
        motion_adj_neck_dir(pEm, -1);
        pEm->mNeck_adj_flag = 1;
        pEm->mRno3++;
    case 1:
        if (em2e_run_sub(pEm, pOm->mPos, 114.0f, 0)) {
            pFree->mFlag31 = 2;
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(2741, 64);
            pEm->mRno3++;
        }
        if (pEm->mTimer0 != 0) {
            pEm->mTimer0--;
            break;
        }
        pEm->mEmnpc_rno1 = 1;
        return;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 9) {
            pEm->mpMotion->frame_add_set(0, 0);
        }
        if (em2e_pole_alive(pOm)) {
            tgt_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pOm->mPos[0], pOm->mPos[2]);
            if (ABS(Dir_move(&pEm->mAng_y, tgt_dir, 10)) < 5) {
                pEm->mpMotion->frame_add_set(256, 0);
                pEm->mAng_y = tgt_dir;
                pEm->mRno3++;
            }
            break;
        }
        pEm->mEmnpc_rno1 = 1;
        return;
    case 3:
        if (pEm->mpMotion->frame_no_get(0) > 15) {
            pEm->mTimer = 65;
            pEm->mpMotion->mFlag |= 0x20;
            pEm->mJump_flag = 1;
            pFree->mHold = 1;
            pEm->mRno3++;
        }
        break;
    case 4:
        if (pEm->mpMotion->frame_no_get(0) >= 73) {
            pFree->mHold = 2;
            pEm->mRno3++;
        }
    case 5:
        if (pEm->mTimer != 0) {
            pEm->mTimer--;
            break;
        }
        pEm->mRno3++;
        break;
    case 6:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(782, 64);
            sceVu0CopyVector(pos, pOm->mPos);
            pos[1] = pos[1] + 360.0f;
            sceVu0CopyVector(pEm->mPos, pos);
            pFree->mHold = 2;
            pEm->mEmnpc_rno1 = 1;
            pEm->mJump_flag = 0;
        }
        break;
    }
    pEm->mCondition |= 2;
}

#endif
