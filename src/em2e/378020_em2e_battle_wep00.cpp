// em2e_battle_wep00  0x378020  (2140 B)  from em2e.cpp
// Armed battle think for enemy 2e. When the pole timer (+0x9ba) runs out it
// looks for the nearest standing jump pole (action 53, or 49 with the hold
// flag cleared when none is left) and restarts the timer at 600. Otherwise,
// with a target: a one-time low-life retreat (action 42), then an attack
// picked by attack type (+0x9c5). With little life and fewer than three
// poles standing it uses fixed actions (a 200-unit wall check behind it
// chooses 43 or 56); otherwise it draws from the 16-entry tables at
// 0x4732a0/b0/c0. It drops a target that is down (action 49), re-checks the
// pole for action 53, may fire arrows (action 39) when the player is
// stunned or far away, and turns toward the player when it is off screen.
//
// Load-bearing source shapes:
//  - same-file build (tu_build_function.py --callee em2e_set_action): the
//    static callee is what makes MWCC keep v0 free and use v1/a-registers
//    in the action blocks. A one-function build is ~470 words off.
//  - the pole count is an inline returning signed char with the int
//    counter `n = (signed char)(n + 1)`, guarded by `life < max / 2`.
//  - the few-poles test is written `<= 0` (unsigned char) to get bgtz.
//  - the move-behind offset is an inline taking (pos, dist, short dir).
//  - the view test is Vu0ViewClipFlagNeg; Dir_get returns int.
// Verified byte-exact.

#pragma inline_depth(8)
#include "include/vu0.h"

class classOBJ_MODEL;
class classADJ_SCR_MAN;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classCHR {
public:
    unsigned char _pad_0[1];
    unsigned char mFlag1;           // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
};

struct EM2E_FREE {
    unsigned char _pad_0[4];
    float mDist;                    // +0x4
    unsigned char _pad_8[0x12];
    unsigned short mTimer;          // +0x1a
    unsigned char _pad_1c[9];
    unsigned char mType;            // +0x25
    unsigned char _pad_26[1];
    unsigned char mLow;             // +0x27
    unsigned char _pad_28[5];
    signed char mPole_no2;          // +0x2d
    unsigned char mHold;            // +0x2e
    unsigned char _pad_2f[0xf];
    short mTimer2;                  // +0x3e
    unsigned char _pad_40[0xd];
    signed char mPole_no;           // +0x4d
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[1];
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x76];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x2cc];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x190];
    classCHR *mpTarget;             // +0x514
    unsigned char _pad_518[0x488];
    EM2E_FREE mFree;                // +0x9a0
    unsigned char _pad_9ee[0x10];
};

extern unsigned int DAT_00473280[];
extern unsigned char DAT_004732a0[];
extern unsigned char DAT_004732b0[];
extern unsigned char DAT_004732c0[];
extern classWORK_MAN DAT_004e69e0;
extern classCHR *DAT_004e6e60;
extern classADJ_SCR_MAN DAT_004c8a60;
extern float DAT_004d3ab0[4][4];
extern short DAT_004c8b62;
extern float DAT_004232f0[];
extern int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

signed char em2e_search_jump_pole(signed char pole_no, signed char pole_no_old, float *pos, unsigned char type);
static void em2e_set_action(classEMNPC_EX *p, unsigned char action)
{
    char *q = (char *)p + 0x9a0;
    if (action == 39) {
        action = 39;
    }
    if (*(unsigned char *)(q + 0x28) != 1) {
        *(unsigned char *)(q + 0x29) = action;
    }
    else {
        *(unsigned char *)(q + 0x29) = *((unsigned char *)p + 0x16);
    }
    *(unsigned char *)(q + 0x28) = 1;
    if (*((signed char *)p + 0x4cd) < 0) {
        *((signed char *)p + 0x4cd) = 1;
    }
    *(unsigned char *)(q + 0x3a) = 0;
    *(unsigned char *)(q + 0x2a) = 0;
    *(unsigned char *)(q + 0x2b) = 0;
    *((unsigned char *)p + 0x16) = action;
    *((unsigned char *)p + 0x17) = 0;
    *((unsigned char *)p + 0x739) = 0;
}
int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
int Dir_get(float, float, float, float);
short Dir_ck(short, short, short);

static inline float Sin(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

static inline float Cos(short ang)
{
    return DAT_004232f0[(ang + 0x400) & 0xfff];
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

static inline unsigned char em2e_act_mode(classEMNPC_EX *pEm)
{
    unsigned char no;

    if (pEm->mRno2 < 32) {
        no = 0;
    } else if (pEm->mRno2 < 48) {
        no = 1;
    } else {
        no = 2;
    }
    return no;
}

static inline unsigned char em2e_life_ck(classEMNPC_EX *pEm, EM2E_FREE *pFree)
{
    if (pFree->mLow == 0 && pEm->mLife < pEm->mLife_max / 4 && pFree->mDist > 500.0f) {
        pFree->mLow = 1;
        em2e_set_action(pEm, 42);
        return 1;
    }
    return 0;
}

static inline signed char em2e_pole_num_get(void)
{
    int pole_num;
    unsigned char i;

    pole_num = 0;
    for (i = 0; i < 7; i++) {
        if (em2e_pole_alive((classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[i]))) {
            pole_num = (signed char)(pole_num + 1);
        }
    }
    return pole_num;
}

static inline unsigned char em2e_pole_few(classEMNPC_EX *pEm)
{
    if (pEm->mLife < pEm->mLife_max / 2) {
        if (em2e_pole_num_get() < 3) {
            return 1;
        }
    }
    return 0;
}

static inline unsigned char em2e_tgt_ck(classEMNPC_EX *pEm)
{
    if ((pEm->mpTarget->mCondition2 & 0x40) && em2e_act_mode(pEm) == 1) {
        return 1;
    }
    return 0;
}

static inline unsigned char em2e_free_ck(classEMNPC_EX *pEm)
{
    unsigned char i;

    if (*(short *)((char *)pEm + 0x9de) != 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (((pEm->mFree1 >> i) & 1) && ((unsigned char)(pEm->mFree0 >> i) & 1)) {
            return 1;
        }
    }
    return 0;
}

static inline void em2e_vec_move(float *pos, float dist, short dir)
{
    pos[0] = pos[0] + dist * Sin(dir);
    pos[2] = pos[2] + dist * Cos(dir);
}

void em2e_battle_wep00(classEMNPC_EX *pEm)
{
    sceVu0FVECTOR pos_t;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR check_pos;
    EM2E_FREE *pFree;
    unsigned char flag;
    short ret;

    pFree = &pEm->mFree;
    if (pFree->mTimer == 0) {
        pFree->mPole_no = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 1);
        if (pFree->mPole_no < 0) {
            pFree->mHold = 0;
            em2e_set_action(pEm, 49);
        } else {
            em2e_set_action(pEm, 53);
        }
        pFree->mTimer = 600;
        return;
    }
    if (pEm->mpTarget == 0) {
        return;
    }
    if (em2e_life_ck(pEm, pFree)) {
        return;
    }
    if (pEm->mpTarget == 0) {
        em2e_set_action(pEm, 49);
    } else {
        if (em2e_pole_few(pEm) <= 0) {
            switch (pFree->mType) {
            case 1:
            case 2:
                em2e_set_action(pEm, DAT_004732a0[RAND() & 0xf]);
                break;
            case 3:
                em2e_set_action(pEm, DAT_004732b0[RAND() & 0xf]);
                break;
            case 4:
                em2e_set_action(pEm, DAT_004732c0[RAND() & 0xf]);
                break;
            }
        } else {
            switch (pFree->mType) {
            case 1:
            case 2:
                sceVu0CopyVector(pos, pEm->mPos);
                pos[1] += 80.0f;
                sceVu0CopyVector(pos_t, pos);
                em2e_vec_move(pos_t, -200.0f, pEm->mAng_y);
                if (Adj_scr_line_check(&DAT_004c8a60, 1, pos_t, pos, 0, 0) & 1) {
                    em2e_set_action(pEm, 43);
                } else {
                    em2e_set_action(pEm, 56);
                }
                break;
            case 3:
                em2e_set_action(pEm, DAT_004732b0[RAND() & 0xf]);
                break;
            case 4:
                em2e_set_action(pEm, 44);
                break;
            }
        }
        if (em2e_tgt_ck(pEm)) {
            if (pEm->mpTarget->mFlag1) {
                pEm->mpTarget = DAT_004e6e60;
            }
            em2e_set_action(pEm, 49);
        }
    }
    if (pEm->mRno2 == 53) {
        pFree->mPole_no = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 1);
        if (pFree->mPole_no < 0) {
            pFree->mHold = 0;
            em2e_set_action(pEm, 37);
        }
    }
    flag = 0;
    if ((DAT_004e6e60->mCondition & 0x20000000000000UL) && (DAT_004e6e60->mCondition & 0x8000000)) {
        flag = 1;
    }
    if (pFree->mDist > 1800.0f && (unsigned int)RAND() % 3 == 0) {
        flag = 1;
    }
    if (flag) {
        if (em2e_free_ck(pEm)) {
            em2e_set_action(pEm, 39);
            pFree->mTimer2 = 700;
        }
    }
    sceVu0CopyVector(check_pos, pEm->mPos);
    check_pos[3] = 50.0f;
    if (Vu0ViewClipFlagNeg(DAT_004d3ab0, check_pos) & 0xf0) {
        ret = 0;
        if (pEm->mpTarget == DAT_004e6e60 && em2e_act_mode(pEm) == 1 && (RAND() & 3)) {
            ret = 1;
        }
        if (ret) {
            ret = Dir_ck(Dir_get(pEm->mpTarget->mPos[0], pEm->mpTarget->mPos[2], pEm->mPos[0], pEm->mPos[2]), DAT_004c8b62, 10);
            if (ret < 0) {
                em2e_set_action(pEm, 11);
            } else if (ret > 0) {
                em2e_set_action(pEm, 10);
            }
        }
    }
}
