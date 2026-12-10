// Recovered from em2e.cpp: em2e_battle_no_wep at 0x377bb0, 1136 bytes.
// Unarmed battle think of em2e: look for a usable bow, retreat once when
// hurt, keep the bird supply and jump poles in view, otherwise draw an
// action by attack type from the 16-entry tables at 0x4732d0/e0/f0.
//
// Same-file build: em2e_set_action is defined static here (as in
// em2e_battle_wep00) so MWCC keeps v0 free in the action blocks; register
// with register_function.py --callee.

#ifndef RECOVERED_EM2E_BATTLE_NO_WEP_CPP
#define RECOVERED_EM2E_BATTLE_NO_WEP_CPP

class classWORK_MAN;

class classOM {
public:
    unsigned char _pad_0[0x382];
    short mLife;                    // +0x382
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x397 - 3];
    signed char mStatus;            // +0x397
};

struct EM2E_FREE {
    unsigned char _pad_0[4];
    float mDist;                    // +0x04
    unsigned char _pad_8[8];
    classWEAPON *mpWep;             // +0x10
    unsigned char _pad_14[4];
    unsigned short mTimer0;         // +0x18
    unsigned short mTimer;          // +0x1a
    unsigned char _pad_1c[9];
    unsigned char mType;            // +0x25
    unsigned char _pad_26[1];
    unsigned char mLow;             // +0x27
    unsigned char _pad_28[5];
    signed char mPole_no2;          // +0x2d
    unsigned char mHold;            // +0x2e
    unsigned char _pad_2f[3];
    unsigned char m32;              // +0x32
    unsigned char _pad_33[0xb];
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
    unsigned char mFree2;           // +0x1a
    unsigned char _pad_1b[0x75];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x2e0];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x190];
    void *mpTarget;                 // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM2E_FREE mFree;                // +0x9a0
    unsigned char _pad_9ee[0x10];
};

extern unsigned int DAT_00473280[];
extern unsigned char DAT_004732d0[];
extern unsigned char DAT_004732e0[];
extern unsigned char DAT_004732f0[];
extern classWORK_MAN DAT_004e69e0;
extern int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" int em2e_think_interrupt01(classEMNPC_EX *);
extern "C" void em2e_search_target(classEMNPC_EX *);
extern "C" classWEAPON *em_useful_weapon_search(classEMNPC_EX *, int, float);
extern "C" classOM *set_no_work_get(classWORK_MAN *, int, unsigned int);
extern "C" int em2e_bird_num_ck(classEMNPC_EX *, int);
extern "C" void em2e_set_bird(classEMNPC_EX *, int);
extern "C" signed char em2e_search_jump_pole(signed char, signed char, float *, unsigned char);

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

static inline unsigned char em2e_life_ck(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    if (pFree->mLow == 0 && pEm->mLife < pEm->mLife_max / 4 && pFree->mDist > 500.0f) {
        pFree->mLow = 1;
        em2e_set_action(pEm, 42);
        return 1;
    }
    return 0;
}

static inline int em2e_pole_num_get(void)
{
    int pole_num;
    unsigned char i;

    pole_num = 0;
    for (i = 0; i < 7; i++) {
        if (em2e_pole_alive(set_no_work_get(&DAT_004e69e0, 8, DAT_00473280[i]))) {
            pole_num = (signed char)(pole_num + 1);
        }
    }
    return pole_num;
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

void em2e_battle_no_wep(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree;
    classWEAPON *pWep;

    pFree = &pEm->mFree;
    if (em2e_think_interrupt01(pEm) == 0 && pEm->mEmnpc_rno1 != 0) {
        if (pFree->m32) {
            em2e_search_target(pEm);
        }
        else {
            pFree->m32 = 1;
        }
        if (pEm->mpWeapon[1] == 0) {
            pWep = em_useful_weapon_search(pEm, 17, 4000.0f);
            if (pWep && pWep->mId == 218 && pWep->mStatus == 0) {
                pFree->mpWep = pWep;
                pFree->mTimer0 = 1800;
                em2e_set_action(pEm, 48);
                return;
            }
        }
        if (em2e_life_ck(pEm)) {
            return;
        }
        if (pFree->mTimer0 == 0) {
            if (em2e_pole_num_get() == 0) {
                pFree->mHold = 0;
            }
            if (pFree->mHold) {
                pEm->mFree2 |= 2;
                if (em2e_bird_num_ck(pEm, 2) == 0) {
                    em2e_set_bird(pEm, 2);
                }
            }
            pFree->mTimer0 = 1800;
        }
        if (pFree->mHold) {
            pFree->mPole_no = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 1);
            if (pFree->mPole_no < 0) {
                pFree->mHold = 0;
            }
            else {
                em2e_set_action(pEm, 53);
                return;
            }
        }
        if (pEm->mpTarget == 0) {
            em2e_set_action(pEm, 49);
        }
        else {
            switch (pFree->mType) {
            case 4:
                em2e_set_action(pEm, DAT_004732f0[RAND() & 0xf]);
                break;
            case 3:
                em2e_set_action(pEm, DAT_004732e0[RAND() & 0xf]);
                break;
            case 2:
            case 1:
                em2e_set_action(pEm, DAT_004732d0[RAND() & 0xf]);
                break;
            case 0:
                em2e_set_action(pEm, 0);
                break;
            }
        }
    }
    if (pEm->mRno2 == 39) {
        if (!em2e_free_ck(pEm)) {
            em2e_set_action(pEm, 0);
        }
        else {
            pFree->mTimer2 = 300;
        }
    }
}

#endif
