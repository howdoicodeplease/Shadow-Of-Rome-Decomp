// Recovered from em2e.cpp: em2e_jump_pole at 0x372270, 1500 bytes.

// em2e_jump_pole at 0x372270, 1500 bytes.

#ifndef RECOVERED_EM2E_JUMP_POLE_CPP
#define RECOVERED_EM2E_JUMP_POLE_CPP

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
    unsigned char _pad_0[0xc];
    float mDist;                    // +0xc
    unsigned char _pad_10[0x12];
    short mDir;                     // +0x22
    unsigned char _pad_24[8];
    signed char mPole_next;         // +0x2c
    signed char mPole_no2;          // +0x2d
    unsigned char _pad_2e[3];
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
extern float DAT_004232f0[];
extern "C" float sqrtf(float);

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" unsigned char em2e_run_sub(classEMNPC_EX *, float *, float, unsigned char);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);


static inline float Sin(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

static inline float Cos(short ang)
{
    return DAT_004232f0[(ang + 0x400) & 0xfff];
}

static inline void em2e_pos_move(classEMNPC_EX *pEm, float dist, short dir)
{
    pEm->mPos[0] = pEm->mPos[0] + dist * Sin(dir);
    pEm->mPos[2] = pEm->mPos[2] + dist * Cos(dir);
}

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

void em2e_jump_pole(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree;
    classOM * pOm;
    classOM * pOm2;
    float dist;
    short tgt_dir;

    pFree = &pEm->mFree;
    pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_no]);
    pFree->mFlag31 = 0;
    if (!em2e_pole_alive(pOm)) {
        pFree->mHold = 0;
        pEm->mJump_flag = 0;
        pEm->mEmnpc_rno1 = 1;
        return;
    }
    switch (pEm->mRno3) {
    case 0:
        if (pFree->mPole_next == -1) {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        pEm->mJump_flag = 1;
        com_wep_ex_motion_set(pEm, 4, 111);
        pEm->mpMotion->set(2740, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->mNeck_adj_flag = 1;
        pEm->mRno3++;
        break;
    case 1:
    case 2:
        pEm->mJump_flag = 1;
        if (pEm->mRno3 == 1) {
            if (pEm->mpMotion->frame_no_get(0) > 6) {
                pEm->mpMotion->frame_add_set(0, 0);
                pEm->mRno3++;
            }
        }
        pOm2 = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_next]);
        if (em2e_pole_alive(pOm2)) {
            tgt_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pOm2->mPos[0], pOm2->mPos[2]);
            if (!Dir_move(&pEm->mAng_y, tgt_dir, 96)) {
                if (pEm->mRno3 == 2) {
                    pEm->mAng_y = tgt_dir;
                    pEm->mpMotion->frame_add_set(256, 0);
                    pEm->mRno3++;
                }
            }
            break;
        }
        pEm->mEmnpc_rno1 = 1;
        return;
    case 3:
        pEm->mJump_flag = 1;
        pOm2 = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_next]);
        if (!em2e_pole_alive(pOm2)) {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(0x100003b4, 64);
            tgt_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pOm2->mPos[0], pOm2->mPos[2]);
            sceVu0CopyVector(pos, pOm2->mPos);
            pos[1] = pos[1] + 360.0f;
            pFree->mDist = (sqrtf((pOm2->mPos[0] - pEm->mPos[0]) * (pOm2->mPos[0] - pEm->mPos[0])
                                + (pOm2->mPos[2] - pEm->mPos[2]) * (pOm2->mPos[2] - pEm->mPos[2])) - 605.6f) / 21.0f;
            pFree->mDir = tgt_dir;
            em2e_pos_move(pEm, pFree->mDist, pFree->mDir);
            pFree->mPole_no2 = pFree->mPole_no;
            pFree->mPole_no = pFree->mPole_next;
            pFree->mHold = 1;
            pEm->mRno3++;
        }
        break;
    case 4:
        pEm->mJump_flag = 1;
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(0x200003b4, 64);
            pFree->mHold = 2;
            pEm->mRno3++;
        }
        em2e_pos_move(pEm, pFree->mDist, pFree->mDir);
        break;
    case 5:
        pEm->mJump_flag = 1;
        pEm->mPos[0] = pEm->mPos[0] + (pOm->mPos[0] - pEm->mPos[0]) / 6.0f;
        pEm->mPos[2] = pEm->mPos[2] + (pOm->mPos[2] - pEm->mPos[2]) / 6.0f;
        if (pEm->mpMotion->end_check(0)) {
            sceVu0CopyVector(pos, pOm->mPos);
            pos[1] = pos[1] + 360.0f;
            sceVu0CopyVector(pEm->mPos, pos);
            pEm->mEmnpc_rno1 = 1;
            pEm->mJump_flag = 0;
        }
        break;
    }
    pEm->mCondition |= 2;
}

#endif
