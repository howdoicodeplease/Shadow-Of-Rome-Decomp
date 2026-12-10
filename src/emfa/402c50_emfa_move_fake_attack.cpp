// Recovered from emfa.cpp: emfa_move_fake_attack at 0x402c50, 956 bytes.
// big10 clean C

// emfa_move_fake_attack at 0x402c50, 956 bytes (emfa.cpp).

#ifndef RECOVERED_EMFA_MOVE_FAKE_ATTACK_CPP
#define RECOVERED_EMFA_MOVE_FAKE_ATTACK_CPP

#include "include/vu0.h"

class classWEAPON;

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mDist;                    // +0x8
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;                      // +0x14
    unsigned char mLook;            // +0x16
    unsigned char m17;
};

struct WEP_W {
    unsigned char mFlag;
    unsigned char mGroup;
    unsigned char mId;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
    unsigned int seq_get(unsigned int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[0x30 - 0x28];
    unsigned long mCondition2;      // +0x30
    char pad38[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pada0[0xb2 - 0xa0];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad3[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad4[0x4cd - 0x272];
    signed char mMuteki_flag;       // +0x4cd
    char pad4ce[0x51c - 0x4ce];
    WEP_W *mpWeapon[2];             // +0x51c
    char pad524[0x651 - 0x524];
    unsigned char m651;
    char pad652[0x665 - 0x652];
    signed char mCom_damage_type;   // +0x665
    char pad666[0x738 - 0x666];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    char pad73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int com_wep_ex_motion_calc(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, short);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

unsigned char emfa_move_fake_attack(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    unsigned int motion;
    WEP_W *pWep;

    pEm->mCondition |= 2;
    pEm->mCondition2 |= 8;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 0;
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        if (pEm->mCom_damage_type == 0) {
            if (RAND_STEP() % 100 < 50) {
                motion = 123;
            } else {
                motion = 124;
            }
        } else {
            if (RAND_STEP() % 100 < 50) {
                motion = 120;
            } else {
                motion = 121;
            }
        }
        pEm->mpMotion_spline->v2(motion | 0xa00, 64);
        pEm->mMuteki_flag = 70;
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0)) {
            if (pFree->mDist < 400.0f) {
                pWep = pEm->mpWeapon[0];
                if (pWep && (pWep->mId == 23 || pWep->mId == 221)) {
                    if (around_wall_check(pEm, -1, 380.0f, 16)) {
                        emfa_mode_set(pEm, 30);
                        pFree->m14 = RAND_STEP() % 120 + 60;
                    } else {
                        emfa_mode_set(pEm, 4);
                    }
                    break;
                }
                if (!around_wall_check(pEm, -1, 380.0f, 16)) {
                    if (RAND_STEP() & 1) {
                        se_call(0x28fa0900, pEm, pEm->mPos, 0, 0, 0);
                    }
                    emfa_mode_set(pEm, 4);
                    break;
                }
                pFree->m17 = 1;
                pEm->mpMotion_spline->v2(2590, 192);
                pEm->mEmnpc_rno2++;
                break;
            }
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->v1(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    }
    if ((pEm->mpMotion_spline->seq_get(0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 64);
    return 0;
}

#endif
