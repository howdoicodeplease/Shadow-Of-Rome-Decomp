// Recovered from c_enemy_man.cpp: battle_manage_prev at 0x1d40e0, 864 bytes.
// Fable C with vu0.h helper

#ifndef RECOVERED_BATTLE_MANAGE_PREV_CPP
#define RECOVERED_BATTLE_MANAGE_PREV_CPP

// classENEMY_MAN::battle_manage_prev at 0x1d40e0 (c_enemy_man.cpp). Start of
// the frame's battle management: clears the near list, runs the density
// check, then counts every live enemy into its density cell, enters it in
// the distance-sorted near list and counts those targeting the player. From
// that it ranks the enemies by distance, grants the attack permits (at most
// three) and steps the battle timers.

#include "include/vu0.h"

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mFlag;            // +0x30
};

class classEMNPC_CORE {
public:
    unsigned char mFlag0;           // +0x0
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mTarget_no;               // +0x382
    unsigned char _pad_384[0x450 - 0x384];
    unsigned char mStatus;          // +0x450
    unsigned char _pad_451;
    unsigned char mBattle_flag;     // +0x452
    unsigned char _pad_453[0x514 - 0x453];
    classPLAYER *mpTarget;          // +0x514
    unsigned char _pad_518[0x744 - 0x518];
    float mTarget_dis;              // +0x744
    unsigned char _pad_748[4];
    unsigned char mNear_rank;       // +0x74c
    unsigned char mPl_rank;         // +0x74d
    unsigned char _pad_74e[0x77a - 0x74e];
    signed char mAtck_req;          // +0x77a
    signed char mAtck_permit;       // +0x77b
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;           // +0x0
    classEMNPC_CORE *pEm;           // +0x4
};

struct ENEMY_NEAR_LIST {
    classEMNPC_CORE * pEm;         // +0x0
    float Dis;                     // +0x4
    signed char Flag;              // +0x8
    unsigned char _pad_9[3];
    ENEMY_NEAR_LIST * pPrev;       // +0xc
    ENEMY_NEAR_LIST * pNext;       // +0x10
};

struct EM_DENSITY_WORK {
    float x;                        // +0x0
    float z;                        // +0x4
    signed char mCount[2];          // +0x8
    signed char mSum;               // +0xa
    unsigned char mOn_route;        // +0xb
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x28];
    unsigned char *mpLock;          // +0x28
    unsigned char _pad_2c[0x6c - 0x2c];
    ENEMY_NEAR_LIST mNear_list[16]; // +0x6c
    ENEMY_NEAR_LIST * mpNear_top;  // +0x1ac
    short mNear_num;               // +0x1b0
    short mPermit_num;             // +0x1b2
    signed char m1b4;               // +0x1b4
    signed char m1b5;               // +0x1b5
    signed char m1b6;               // +0x1b6
    signed char mPl_target_num;     // +0x1b7
    short m1b8;                     // +0x1b8
    short m1ba;                     // +0x1ba
    short m1bc;                     // +0x1bc
    signed char m1be;               // +0x1be
    signed char m1bf;               // +0x1bf
    signed char m1c0;               // +0x1c0
    signed char m1c1;               // +0x1c1
    unsigned char _pad_1c2[2];
    int m1c4;                       // +0x1c4
    signed char mDensity_check_flag; // +0x1c8
    signed char mDensity_side;      // +0x1c9
    short mDensity_check_timer;     // +0x1ca
    signed char mDensity_limit;     // +0x1cc
    unsigned char _pad_1cd[0x1e0 - 0x1cd];
    sceVu0FVECTOR mDensity_origin;  // +0x1e0
    unsigned char _pad_1f0[0x210 - 0x1f0];
    float mDensity_grid_size;       // +0x210
    short mDensity_grid_num_x;      // +0x214
    short mDensity_grid_num_z;      // +0x216
    EM_DENSITY_WORK * mpDensity;    // +0x218
    void battle_manage_prev(void);
    void density_check(void);
    ENEMY_NEAR_LIST * near_list_set(classEMNPC_CORE * pEm, float dis);
    inline void density_grid_get(float *v, int *x, int *z)
    {
        *x = Vu0FloatToInt(v[0] / mDensity_grid_size);
        *z = Vu0FloatToInt(v[2] / mDensity_grid_size);
    }
    inline EM_DENSITY_WORK * density_work_get(int x, int z)
    {
        if (mpDensity == 0) return 0;
        if (x < 0 || x >= mDensity_grid_num_x || z < 0 || z >= mDensity_grid_num_z) return 0;
        return (mpDensity + z * mDensity_grid_num_x) + x;
    }
};

extern WORK_MAN_LIST *DAT_004e69e8;
extern classPLAYER *DAT_004e6e60;

void classENEMY_MAN::battle_manage_prev(void)
{
    WORK_MAN_LIST *pWork_man_list;
    ENEMY_NEAR_LIST *pNear_list;
    classEMNPC_CORE *pEm;
    classPLAYER *pPl;
    int permit_point;
    int i;
    int rank;
    int rank2;
    int pl_target_ok_num;

    pPl = DAT_004e6e60;
    for (i = 0; i < 16; i++) {
        mNear_list[i].pEm = 0;
        mNear_list[i].pPrev = 0;
        mNear_list[i].pNext = 0;
    }
    mpNear_top = 0;
    mNear_num = 0;
    mPermit_num = 0;
    m1be = 0;
    density_check();
    mPl_target_num = 0;
    pl_target_ok_num = 0;
    for (pWork_man_list = DAT_004e69e8; pWork_man_list; pWork_man_list = pWork_man_list->pNext) {
        pEm = pWork_man_list->pEm;
        if (pEm->mFlag0 & 8) {
            continue;
        }
        if (pEm->mStatus >= 4) {
            continue;
        }
        if (mDensity_check_flag) {
            sceVu0FVECTOR v;
            EM_DENSITY_WORK *pDens;
            int x;
            int z;

            sceVu0SubVector(v, pEm->mPos, mDensity_origin);
            density_grid_get(v, &x, &z);
            pDens = density_work_get(x, z);
            if (pDens) {
                pDens->mCount[mDensity_side]++;
            }
        }
        pNear_list = near_list_set(pEm, pEm->mTarget_dis);
        if ((pEm->mBattle_flag & 1) && pEm->mTarget_no >= 0) {
            pl_target_ok_num++;
            if (pEm->mpTarget == pPl) {
                mPl_target_num++;
                if (pEm->mAtck_req) {
                    pEm->mAtck_permit = 0;
                    if (pNear_list) {
                        pNear_list->Flag = 1;
                    }
                }
            }
        }
    }
    m1c0 = m1bf;
    if (mPl_target_num < m1c0) {
        m1be = m1c0 - mPl_target_num;
    }
    m1c1 = 0;
    if (m1c0 < pl_target_ok_num && ((pl_target_ok_num - m1c0) & 1)) {
        m1c1 = 1;
    }
    permit_point = 3;
    rank2 = 0;
    rank = 0;
    for (pNear_list = mpNear_top; pNear_list; pNear_list = pNear_list->pNext) {
        pNear_list->pEm->mNear_rank = rank++;
        if (pNear_list->pEm->mpTarget == pPl) {
            pNear_list->pEm->mPl_rank = rank2++;
        }
        if (pNear_list->Flag) {
            pNear_list->pEm->mAtck_permit = 1;
            mPermit_num++;
            if (--permit_point <= 0) {
                break;
            }
        }
    }
    if (pPl->mFlag & 8) {
        m1b4 = 1;
    } else {
        m1b4 = 1;
    }
    m1b5 = 0;
    m1b6 = 0;
    m1b8 = 0;
    if (m1ba >= 0) {
        m1ba--;
    } else if (m1bc >= 0) {
        m1bc--;
    } else {
        m1c4 = 0;
    }
    if (mpLock && (*mpLock & 8)) {
        mpLock = 0;
    }
}

#endif
