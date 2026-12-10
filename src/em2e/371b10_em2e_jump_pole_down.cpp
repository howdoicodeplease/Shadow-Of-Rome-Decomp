// Recovered from em2e.cpp: em2e_jump_pole_down at 0x371b10, 900 bytes.

#ifndef RECOVERED_EM2E_JUMP_POLE_DOWN_CPP
#define RECOVERED_EM2E_JUMP_POLE_DOWN_CPP

// Recovered from em2e.cpp: em2e_jump_pole_down at 0x371b10, 900 bytes.
// Enemy 2e jumps down from the pole it holds. While still on the first steps
// it gives up if the pole object is gone or broken. Step 0 starts the jump
// motion; step 1 waits for frame 11, finds the floor 136 units ahead and sets
// the fall speed so it lands there; step 2 lets go of the pole at frame 16;
// step 3 waits for frame 32; step 4 moves it down until frame 66; step 5 waits
// for the motion to end, snaps it to the floor and returns to the normal
// state.

#include "include/vu0.h"

class classOBJ_MODEL;
class classADJ_SCR_LINE;

class classOM {
public:
    unsigned char _pad_0[0x382];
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
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned int frame_no_get(unsigned int no);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x1a];
    short mTimer;                   // +0x1a
    unsigned char _pad_1c[0x15];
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
    unsigned char _pad_220[0x24];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0xc];
    float mRate_y;                  // +0x254
    unsigned char _pad_258[0x270];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x270];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_00473280[];
extern classWORK_MAN DAT_004e69e0;
extern float DAT_004232f0[];
extern classADJ_SCR_LINE DAT_004bd8c0;

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);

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

static inline float Sin(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

static inline float Cos(short ang)
{
    return DAT_004232f0[(ang + 0x400) & 0xfff];
}

void em2e_jump_pole_down(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree;
    classOM * pOm;
    float height;

    pFree = &pEm->mFree;
    pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_no]);
    pFree->mFlag31 = 0;
    if (pEm->mRno3 < 4) {
        if (!em2e_pole_alive(pOm)) {
            pFree->mHold = 0;
            pEm->mJump_flag = 0;
            pEm->mEmnpc_rno1 = 1;
            return;
        }
    }
    switch (pEm->mRno3) {
    case 0:
        com_wep_ex_motion_set(pEm, 4, 111);
        pEm->mpMotion->frame_add_set(2774, 64);
        pEm->mJump_flag = 1;
        pEm->mRno3++;
        break;
    case 1:
        pEm->mJump_flag = 1;
        if (pEm->mpMotion->frame_no_get(0) > 10) {
            {
                short ang;
                sceVu0CopyVector(pos, pEm->mPos);
                ang = pEm->mAng_y;
                pos[0] = pos[0] + 136.0f * Sin(ang);
                pos[2] = pos[2] + 136.0f * Cos(ang);
            }
            if (floor_check_pos(&DAT_004bd8c0, pos, &height) == 0) {
                pEm->mEmnpc_rno1 = 1;
                return;
            }
            height = (pEm->mPos[1] - height) - 304.0f;
            pEm->mRate_y = (-2.0f * height) / 1156.0f;
            pEm->mSpd_y = 0.0f;
            pEm->mRno3++;
        }
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) >= 16) {
            pFree->mHold = 1;
            pEm->mRno3++;
        }
    case 3:
        pEm->mJump_flag = 1;
        if (pEm->mpMotion->frame_no_get(0) > 31) {
            pEm->mRno3++;
        }
        break;
    case 4:
        pEm->mPos[1] = pEm->mPos[1] + pEm->mSpd_y;
        pEm->mSpd_y = pEm->mSpd_y + pEm->mRate_y;
        if (pEm->mpMotion->frame_no_get(0) > 65) {
            pEm->mRno3++;
        }
        break;
    case 5:
        if (pEm->mpMotion->end_check(0)) {
            pFree->mTimer = 600;
            sceVu0CopyVector(pos, pEm->mPos);
            pos[1] = pos[1] + 100.0f;
            if (floor_check_pos(&DAT_004bd8c0, pos, &height) == 0) {
                pEm->mPos[1] = height;
            }
            pFree->mHold = 0;
            pEm->mJump_flag = 0;
            pEm->mSpd_y = 0.0f;
            pEm->mRate_y = 0.0f;
            pEm->mEmnpc_rno1 = 1;
        }
        break;
    }
    pEm->mCondition |= 2;
}

#endif
