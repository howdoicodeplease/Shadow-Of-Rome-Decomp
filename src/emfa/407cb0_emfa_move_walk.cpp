// Recovered from emfa.cpp: emfa_move_walk at 0x407cb0, 3068 bytes.
// fable2 clean C

// Recovered from emfa.cpp: emfa_move_walk at 0x407cb0, 3068 bytes.
// Walk state of emfa: one sub-state per weapon type. When the step timer runs
// out or the motion ends, distance, walls and random rolls pick the next walk
// motion or another mode.

#ifndef RECOVERED_EMFA_MOVE_WALK_CPP
#define RECOVERED_EMFA_MOVE_WALK_CPP

struct WEP_MODEL {
    unsigned char _pad_0[0xf0];
    float mPos[4];                         // +0xf0
};

class classWEAPON {
public:
    unsigned char _pad_0[0xe0];
    WEP_MODEL * mpModel;                   // +0xe0
};

struct EMFA_FREE {
    classWEAPON * mpWep;                   // +0x00
    int m4;
    float mDist;                           // +0x08
    short mc;                              // +0x0c
    short me;
    float m10;                             // +0x10
    short m14;                             // +0x14
    unsigned char mLook;                   // +0x16
    unsigned char m17;                     // +0x17
    unsigned char _pad_18[0x22 - 0x18];
    unsigned char m22;                     // +0x22
};

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int m34;                      // +0x34
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[8];
    unsigned long m30;                     // +0x30
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    short mTimer1;                         // +0x272
    unsigned char _pad_274[0x380 - 0x274];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x514 - 0x384];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x738 - 0x652];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char mEmnpc_rno3;             // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                       // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" unsigned char emfa_wep_type_ck(classEMNPC_EX *);
extern "C" int com_wep_ex_motion_calc(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int around_wall_check(classEMNPC_EX *, int, int, float);
extern "C" int Dir_move(short *, short, short);

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode, unsigned char sub = 0)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = sub;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline void emfa_walk_set(classEMNPC_EX *pEm, unsigned char chg, int mot)
{
    com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
    if (chg < 2) {
        pEm->mpMotion->set(mot | 0xa00, 80);
    }
    else {
        pEm->mpMotion->set(mot | 0xa00, 64);
    }
}

unsigned char emfa_move_walk(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;
    unsigned char chg = 0;
    int mot;
    int ret;

    pEm->mCondition |= 2;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 3;
        if (RAND_STEP() % 3 == 0) {
            pFree->m17 |= 4;
        }
        pEm->mTimer0 = 180;
        pEm->mTimer1 = 0;
        switch (emfa_wep_type_ck(pEm)) {
        case 0:
        case 1:
            pEm->mEmnpc_rno2 = 10;
            break;
        case 2:
            pEm->mEmnpc_rno2 = 40;
            break;
        case 3:
            pEm->mTimer0 = 0;
            pEm->mEmnpc_rno2 = 20;
            break;
        case 4:
            pEm->mEmnpc_rno2 = 30;
            break;
        default:
            pEm->mEmnpc_rno2 = 10;
            break;
        }
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        pEm->mpMotion->set(2560, 80);
        pEm->mEmnpc_rno3 = 0;
        break;
    case 10:
        if (pEm->mTimer1 == 0) {
            chg = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            chg = 2;
        }
        if (chg) {
            if (pEm->mpTarget) {
                if (pFree->mDist < 200.0f) {
                    ret = around_wall_check(pEm, 14, 84, 200.0f);
                    if (RAND_STEP() % 100 < 40 && !(ret & 0x10)) {
                        if (RAND_STEP() % 100 < 70) {
                            emfa_mode_set(pEm, 1);
                        }
                        else {
                            emfa_mode_set(pEm, 4);
                        }
                    }
                    if (!(ret & 0x40)) {
                        emfa_mode_set(pEm, 1, 1);
                    }
                    else {
                        emfa_mode_set(pEm, 1, 2);
                    }
                    pFree->m14 = 0;
                    return 0;
                }
                else if (pFree->mDist < 500.0f) {
                    around_wall_check(pEm, 14, 84, 200.0f);
                    if (RAND_STEP() % 100 < 60) {
                        pEm->mTimer1 = RAND_STEP() % 60 + 30;
                    }
                    else {
                        emfa_mode_set(pEm, 0);
                    }
                    return 0;
                }
                else {
                    mot = 1;
                    pEm->mTimer1 = 20;
                }
            }
            else {
                mot = 1;
                pEm->mTimer1 = 10;
            }
            emfa_walk_set(pEm, chg, mot);
        }
        break;
    case 20:
        if (pEm->mTimer1 == 0) {
            chg = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            chg = 2;
        }
        if (chg) {
            if (pEm->mpTarget) {
                if (pFree->mDist < 350.0f) {
                    if (RAND_STEP() % 100 < 40) {
                        ret = around_wall_check(pEm, 14, 84, 200.0f);
                        if (!(ret & 0x10)) {
                            emfa_mode_set(pEm, 1);
                        }
                        else if (!(ret & 0x40)) {
                            emfa_mode_set(pEm, 1, 1);
                        }
                        else {
                            emfa_mode_set(pEm, 1, 2);
                        }
                    }
                    else {
                        emfa_mode_set(pEm, 0);
                    }
                    if (RAND_STEP() % 100 < 60) {
                        pFree->m14 = 5;
                    }
                    return 0;
                }
                else if (pFree->mDist < 500.0f) {
                    if (RAND_STEP() & 1) {
                        mot = 38;
                        pEm->mTimer1 = 30;
                    }
                    else {
                        emfa_mode_set(pEm, 0);
                        return 0;
                    }
                    chg = 1;
                }
                else if (pFree->mDist < 650.0f) {
                    mot = 1;
                    pEm->mTimer1 = 30;
                }
                else {
                    mot = 2;
                    pEm->mTimer1 = 30;
                }
            }
            else {
                mot = 1;
                pEm->mTimer1 = 30;
                chg = 1;
            }
            emfa_walk_set(pEm, chg, mot);
        }
        break;
    case 30:
        if (pEm->mTimer1 == 0) {
            chg = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            chg = 2;
        }
        if (chg) {
            if (pEm->mpTarget) {
                if (RAND_STEP() % 3 != 0) {
                    pFree->m17 |= 4;
                }
                if (pFree->mDist < 350.0f) {
                    if (around_wall_check(pEm, 14, 64, 400.0f)) {
                        emfa_mode_set(pEm, 0);
                        return 0;
                    }
                    mot = 50;
                    pEm->mTimer1 = 30;
                }
                else if (pFree->mDist < 550.0f) {
                    if (around_wall_check(pEm, 14, 64, 400.0f)) {
                        mot = 50;
                        pEm->mTimer1 = RAND_STEP() % 120 + 60;
                    }
                    else {
                        mot = 49;
                        pEm->mTimer1 = 30;
                    }
                }
                else if (pFree->mDist < 700.0f) {
                    mot = 49;
                    pEm->mTimer1 = 30;
                }
                else {
                    mot = 2;
                    pEm->mTimer1 = 30;
                }
            }
            else {
                mot = 49;
                pEm->mTimer1 = 30;
            }
            emfa_walk_set(pEm, chg, mot);
        }
        break;
    case 40:
        if (pEm->mTimer1 == 0) {
            chg = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            chg = 2;
        }
        if (chg) {
            if (pEm->mpTarget) {
                if (pFree->mDist < 200.0f) {
                    if (around_wall_check(pEm, 14, 16, 200.0f)) {
                        emfa_mode_set(pEm, 1, 1);
                    }
                    else {
                        emfa_mode_set(pEm, 1);
                    }
                    return 0;
                }
                else if (pFree->mDist < 500.0f) {
                    if (RAND_STEP() % 100 < 70) {
                        mot = 38;
                        pEm->mTimer1 = RAND_STEP() % 120 + 60;
                    }
                    else {
                        emfa_mode_set(pEm, 0);
                        return 0;
                    }
                }
                else {
                    mot = 1;
                    pEm->mTimer1 = 20;
                }
            }
            else {
                mot = 1;
            }
            emfa_walk_set(pEm, chg, mot);
        }
        break;
    }
    if (pFree->m14 == 0) {
        return 1;
    }
    if (pEm->mTimer0) {
        pEm->mTimer0--;
    }
    if (pEm->mTimer1) {
        pEm->mTimer1--;
    }
    Dir_move(&pEm->mDir_y, pFree->mc, 96);
    return 0;
}

#endif
