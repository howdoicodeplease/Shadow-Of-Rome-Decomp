// em2e_battle_wep_pole00  0x3767c0  (3124 B)  from em2e.cpp
// Pole-phase battle think for enemy 2e (with a target; without one it
// falls back to action 7). With few poles left and life at a third or
// less it alternates 44/52 on timer +0x3c. Otherwise it picks an attack
// by attack type (+0x25) and a life level (4/5, 3/5, 2/5 of max), with
// random timers. It then drops a downed target and re-checks the pole,
// may jump (52) when on screen, may fire arrows (39) when the player is
// stunned and far away, and runs the 52/7 counters (+0x46/+0x47).
//
// Load-bearing source shapes:
//  - same-file build with em2e_set_action as a static callee (like
//    em2e_battle_wep00, tu_build_function.py --callee).
//  - the few-poles test and the life level are written inline in the
//    function as if/else chains assigning mode and mode_sub; as inline
//    functions the narrowing andi of mode lands one block too early.
//  - check_pos[1] += 80 is written before check_pos[3] = 50.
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
    unsigned char _pad_28[4];
    signed char mPole_no3;          // +0x2c
    signed char mPole_no2;          // +0x2d
    unsigned char mHold;            // +0x2e
    unsigned char _pad_2f[0xd];
    short mTimer3;                  // +0x3c
    short mTimer2;                  // +0x3e
    unsigned char _pad_40[6];
    signed char mCnt0;              // +0x46
    signed char mCnt1;              // +0x47
    unsigned char _pad_48[5];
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

void em2e_battle_wep_pole00(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree;
    unsigned char mode;
    unsigned char mode_sub;
    unsigned char result;
    sceVu0FVECTOR check_pos;

    pFree = &pEm->mFree;
    if (pEm->mpTarget != 0) {
        if (pEm->mLife > pEm->mLife_max / 3) {
            mode = 0;
        } else if (em2e_pole_num_get() < 4) {
            mode = 1;
        } else {
            mode = 0;
        }
        if (pEm->mLife > pEm->mLife_max * 4 / 5) {
            mode_sub = 0;
        } else if (pEm->mLife > pEm->mLife_max * 3 / 5) {
            mode_sub = 1;
        } else if (pEm->mLife > pEm->mLife_max * 2 / 5) {
            mode_sub = 2;
        } else {
            mode_sub = 3;
        }
        if (mode <= 0) {
            switch (pFree->mType) {
            case 1:
            case 2:
                if (pFree->mTimer3 != 0) {
                    if (pFree->mCnt0 != 0) {
                        em2e_set_action(pEm, 52);
                    } else {
                        em2e_set_action(pEm, 7);
                    }
                } else if (pEm->mpTarget != DAT_004e6e60) {
                    if ((unsigned int)RAND() % 3 != 0) {
                        if (pFree->mDist < 1000.0f) {
                            em2e_set_action(pEm, 33);
                            if (mode_sub < 2) {
                                pFree->mTimer3 = 600;
                            } else {
                                pFree->mTimer3 = 300;
                            }
                        } else {
                            em2e_set_action(pEm, 32);
                            if (mode_sub < 2) {
                                pFree->mTimer3 = (unsigned int)RAND() % 180 + 260;
                            } else {
                                pFree->mTimer3 = (unsigned int)RAND() % 180 + 60;
                            }
                        }
                    } else {
                        em2e_set_action(pEm, 44);
                        pFree->mTimer3 = 500;
                    }
                } else {
                    if ((unsigned int)RAND() % 3 != 0) {
                        em2e_set_action(pEm, 32);
                        pFree->mTimer3 = (unsigned int)RAND() % 180 + 260;
                    } else {
                        em2e_set_action(pEm, 44);
                        pFree->mTimer3 = 500;
                    }
                }
                break;
            case 3:
            case 4:
                if (pFree->mTimer3 != 0) {
                    if (pFree->mCnt0 != 0) {
                        em2e_set_action(pEm, 52);
                    } else {
                        em2e_set_action(pEm, 7);
                    }
                } else {
                    if (RAND() & 3) {
                        em2e_set_action(pEm, 32);
                        pFree->mTimer3 = 60;
                        pFree->mTimer2 += 120;
                    } else {
                        em2e_set_action(pEm, 44);
                        pFree->mTimer3 = 180;
                        pFree->mTimer2 += 180;
                    }
                    if (pEm->mpTarget != DAT_004e6e60) {
                        pFree->mTimer3 += 160;
                    }
                    if (mode_sub < 2) {
                        pFree->mTimer3 += (short)((unsigned int)RAND() % 180 + 120);
                    }
                }
                break;
            }
        } else {
            if (pFree->mTimer3 == 0) {
                em2e_set_action(pEm, 44);
                pFree->mTimer3 = 60;
            } else {
                em2e_set_action(pEm, 52);
            }
        }
        if (em2e_tgt_ck(pEm)) {
            if (pEm->mpTarget->mFlag1) {
                pEm->mpTarget = DAT_004e6e60;
            }
            pFree->mPole_no3 = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 0);
            if (pFree->mPole_no3 < 0) {
                em2e_set_action(pEm, 54);
            } else if (pEm->mpTarget == DAT_004e6e60) {
                em2e_set_action(pEm, 52);
            } else {
                em2e_set_action(pEm, 7);
            }
        }
        sceVu0CopyVector(check_pos, pEm->mPos);
        check_pos[1] += 80.0f;
        check_pos[3] = 50.0f;
        if (Vu0ViewClipFlagNeg(DAT_004d3ab0, check_pos) & 0xf0) {
            if (pEm->mpTarget == DAT_004e6e60 && em2e_act_mode(pEm) == 1 && (RAND() & 3)) {
                em2e_set_action(pEm, 52);
            }
        }
        result = 0;
        if ((DAT_004e6e60->mCondition & 0x20000000000000UL) && (DAT_004e6e60->mCondition & 0x8000000) &&
            pFree->mDist > 1800.0f && (RAND() & 1)) {
            result = 1;
        }
        if (result && em2e_free_ck(pEm)) {
            em2e_set_action(pEm, 39);
            pFree->mTimer2 = 300;
            pFree->mTimer3 += 120;
            return;
        }
        if (pEm->mRno2 == 52) {
            pFree->mPole_no3 = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 0);
            if (pFree->mPole_no3 < 0) {
                em2e_set_action(pEm, 54);
            }
        }
        switch (pEm->mRno2) {
        case 52:
            pFree->mCnt0--;
            if (pFree->mCnt0 > 0) {
                break;
            }
            pFree->mCnt0 = 0;
            switch (mode_sub) {
            case 0:
                pFree->mCnt1 = (unsigned int)RAND() % 3 + 4;
                break;
            case 1:
                pFree->mCnt1 = (RAND() & 3) + 3;
                break;
            case 2:
                pFree->mCnt1 = (RAND() & 3) + 2;
                break;
            case 3:
                pFree->mCnt1 = 0;
                break;
            }
            break;
        case 7:
            if (pFree->mCnt1 != 0) {
                pFree->mCnt1--;
                break;
            }
            switch (mode_sub) {
            case 0:
                pFree->mCnt0 = (RAND() & 1) + 1;
                break;
            case 1:
                pFree->mCnt0 = (unsigned int)RAND() % 3 + 2;
                break;
            case 2:
                pFree->mCnt0 = (RAND() & 3) + 2;
                break;
            case 3:
                pFree->mCnt0 = 10;
                break;
            }
            break;
        default:
            if (mode_sub > 2) {
                pFree->mCnt1 = 0;
                pFree->mCnt0 = (unsigned int)RAND() % 3 + 1;
            }
            break;
        }
    } else {
        em2e_set_action(pEm, 7);
    }
}
