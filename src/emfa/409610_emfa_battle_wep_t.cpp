#ifndef RECOVERED_EMFA_BATTLE_WEP_T_CPP
#define RECOVERED_EMFA_BATTLE_WEP_T_CPP

// Recovered from emfa.cpp: emfa_battle_wep_t at 0x409610, 1860 bytes.
// Battle think for an emfa holding a two-handed weapon. Five interrupt
// checks run first (weapon change, counter, guard, turn, follow-up). With
// no target it idles for 240 frames; while the timer runs it waits. Then it
// picks a move by weapon type and distance. Type 4 weapons use 600 and 380
// as the bands (or 350 and 280 when the target is down); type 3 weapons use
// 450 and 750, and switch to mode 92 when the target is down. Each pick
// also restarts the timer. The picked mode is held in an unsigned short,
// which is what gives the daddiu constants.
//
// emfa_wep_type_ck is a static in the same file: the compiler sees that it
// leaves a0 alone, so pEm stays in a0 for emfa_search_wep (same-file build).

class classWEAPON;
class classEMNPC_CORE;

struct WEP {
    char pad0[2];
    unsigned char mKind;            // +0x2
    char pad3[0x4e8 - 3];
    unsigned long m4e8;
};

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mDist;                    // +0x8
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short mTimer;                   // +0x14
    unsigned char mLook;            // +0x16
    unsigned char m17;
    char pad18[0x22 - 0x18];
    unsigned char mRange;           // +0x22
};

struct TGT {
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
};

class classEMNPC_EX {
public:
    char pad0[0x514];
    struct TGT *mpTgt;              // +0x514
    char pad518[4];
    WEP *m51c;                      // +0x51c
    WEP *m520;                      // +0x520
    char pad524[0x738 - 0x524];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char mEmnpc_rno2;      // +0x73a
    unsigned char mEmnpc_rno3;      // +0x73b
    char pad73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned char emfa_wep_chg_ck(classEMNPC_EX *pEm);
unsigned char emfa_counter_ck(classEMNPC_EX *pEm);
unsigned char emfa_guard_ck(classEMNPC_EX *pEm);
unsigned char emfa_turn_ck(classEMNPC_EX *pEm);
unsigned char emfa_oiuchi_ck(classEMNPC_EX *pEm);
classWEAPON *emfa_search_wep(classEMNPC_EX *pEm, float range, unsigned char type);

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    WEP *pWep_rh = pEm->m51c;
    WEP *pWep_lh = pEm->m520;
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->m4e8 & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->m4e8 & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

// Runs the five interrupt checks in order; any one that fires wins.
static inline bool emfa_battle_ck(classEMNPC_EX *pEm)
{
    unsigned char (*ck_tbl[5])(classEMNPC_EX *) = {
        emfa_wep_chg_ck, emfa_counter_ck, emfa_guard_ck, emfa_turn_ck, emfa_oiuchi_ck
    };
    unsigned char i;

    for (i = 0; i < 5; i++) {
        if (ck_tbl[i](pEm)) {
            return true;
        }
    }
    return false;
}

void emfa_battle_wep_t(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;
    unsigned short mode;

    if (emfa_battle_ck(pEm)) {
        return;
    }
    if (pFree->mLook == 0) {
        return;
    }
    if (pEm->mpTgt == 0) {
        emfa_mode_set(pEm, 0);
        pFree->mTimer = 240;
        return;
    }
    if (pFree->mTimer) {
        emfa_mode_set(pEm, 2);
        return;
    }
    switch (emfa_wep_type_ck(pEm)) {
    case 4:
        if (!(pEm->mpTgt->mCondition2 & 8)) {
            if (!(pFree->mDist <= 600.0f)) {
                if (RAND_STEP() % 100 < 45) {
                    mode = 18;
                } else {
                    mode = 35;
                }
                pFree->mTimer = RAND_STEP() % 120 + 200;
            } else if (!(pFree->mDist <= 380.0f)) {
                if (RAND_STEP() % 100 < 50) {
                    mode = 19;
                } else {
                    mode = 18;
                }
                pFree->mTimer = RAND_STEP() % 120 + 200;
            } else {
                if (RAND_STEP() % 100 < 60) {
                    mode = 18;
                } else {
                    mode = 28;
                }
                pFree->mTimer = RAND_STEP() % 30 + 60;
            }
            emfa_mode_set(pEm, mode);
        } else {
            if (!(pFree->mDist <= 350.0f)) {
                emfa_mode_set(pEm, 2);
            } else if (!(pFree->mDist <= 280.0f)) {
                emfa_mode_set(pEm, 19);
            } else {
                emfa_mode_set(pEm, 31);
            }
            pFree->mTimer = RAND_STEP() % 200 + 300;
        }
        break;
    case 3:
        if (!(pEm->mpTgt->mCondition2 & 8)) {
            if (pFree->mDist < 450.0f) {
                if (RAND_STEP() % 100 < 70) {
                    if (RAND_STEP() % 100 < 60) {
                        emfa_mode_set(pEm, 20);
                    } else {
                        emfa_mode_set(pEm, 38);
                    }
                } else {
                    emfa_mode_set(pEm, 21);
                }
                pFree->mTimer = RAND_STEP() % 240 + 120;
            } else if (pFree->mDist < 750.0f) {
                if (RAND_STEP() % 100 < 60) {
                    emfa_mode_set(pEm, 21);
                    pFree->mTimer = RAND_STEP() % 60 + 20;
                } else {
                    if (RAND_STEP() % 100 < 50) {
                        emfa_mode_set(pEm, 38);
                    } else {
                        emfa_mode_set(pEm, 22);
                    }
                    pFree->mTimer = RAND_STEP() % 60 + 60;
                }
            } else {
                pEm->mFree.mLook = 0;
                pEm->mEmnpc_rno0 = 2;
                pEm->mEmnpc_rno1 = 1;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                pFree->mTimer = 80;
            }
        } else {
            emfa_mode_set(pEm, 92);
            pFree->mTimer = 180;
        }
        break;
    }
}

#endif
