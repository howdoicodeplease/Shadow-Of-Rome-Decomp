// Recovered from em22.cpp: em22_move_around at 0x35c720, 1300 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_move_around at 0x35c720, 1300 bytes.
// em22 circles its target for a random time, then picks the next battle mode
// by distance and random; a second timer runs down while the target is busy.

#ifndef RECOVERED_EM22_MOVE_AROUND_CPP
#define RECOVERED_EM22_MOVE_AROUND_CPP

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition2;             // +0x28
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                           // +0x0c
    short m10;                             // +0x10
    short m12;                             // +0x12
    unsigned char _pad_14[0x18 - 0x14];
    unsigned char m18;                     // +0x18
    unsigned char m19;                     // +0x19
    unsigned char m1a;                     // +0x1a
    unsigned char m1b;                     // +0x1b
    unsigned char m1c;                     // +0x1c
    unsigned char m1d;                     // +0x1d
    unsigned char m1e;                     // +0x1e
    unsigned char _pad_1f[0x23 - 0x1f];
    unsigned char m23;                     // +0x23
    unsigned short m24;                    // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd_z;                          // +0x248
    unsigned char _pad_24c[0x258 - 0x24c];
    float m258;                            // +0x258
    unsigned char _pad_25c[0x270 - 0x25c];
    short mTimer0;                         // +0x270
    short mTimer1;                         // +0x272
    unsigned char _pad_274[0x380 - 0x274];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;                      // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x739 - 0x652];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char m73a;                    // +0x73a
    unsigned char m73b;                    // +0x73b
    unsigned char _pad_73c[0x750 - 0x73c];
    short m750;                            // +0x750
    unsigned char _pad_752[0x9a0 - 0x752];
    EM22_FREE mFree;                       // +0x9a0
};

extern unsigned int DAT_004ec270;
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no, int flag = 0)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = flag;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_move_around(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;

    pFree = &pEm->mFree;
    if (pEm->mpTarget == 0) {
        return 1;
    }
    pEm->mCondition |= 2;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m23 = 0;
        pFree->m19 = 1;
        pEm->mpMotion->set(0xaa0a00, 64);
        if (pFree->mDist > 300.0f) {
            pEm->mTimer0 = RAND_STEP() % 60 + 20;
        }
        else if (RAND_STEP() % 100 < 40) {
            pEm->mTimer0 = 5;
        }
        else {
            pEm->mTimer0 = RAND_STEP() % 30 + 10;
        }
        pEm->mTimer1 = 30;
        pEm->mRno3++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            if (pFree->mDist > 300.0f) {
                pEm->mpMotion->set(2561, 64);
            }
            else {
                pEm->mpMotion->set(2610, 64);
            }
        }
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        }
        else if (pFree->mDist < 300.0f) {
            if (RAND_STEP() % 100 < 45) {
                em22_battle_mode_set(pEm, 29);
            }
            else {
                em22_battle_mode_set(pEm, 11);
            }
        }
        else {
            if (RAND_STEP() % 100 < 45) {
                em22_battle_mode_set(pEm, 31);
            }
            else {
                em22_battle_mode_set(pEm, 11);
            }
        }
        if (pEm->mTimer1) {
            if (pFree->mDist < 300.0f && (pEm->mpTarget->mCondition2 & 0x22000001)) {
                pEm->mTimer1--;
            }
        }
        else {
            em22_battle_mode_set(pEm, 11);
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 90);
    return 0;
}

#endif
