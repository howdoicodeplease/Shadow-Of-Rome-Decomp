#ifndef RECOVERED_EMFA_BATTLE_WEP_R_CPP
#define RECOVERED_EMFA_BATTLE_WEP_R_CPP

// Recovered from emfa.cpp: emfa_battle_wep_r at 0x409d60, 908 bytes.
// Battle think for an emfa holding a right-hand weapon. It runs the same
// four interrupt checks and weapon search as emfa_battle_no_wep and waits
// while the timer runs. Otherwise, unless the target is down (mode 2), it
// picks a move by the weapon kind (16 for kinds 0 and 45, 17 or 25 at
// random for kinds 1 and 212, 36 or 37 otherwise) and restarts the timer
// by distance band: 30-149 frames for band 4, 120-239 for band 3 and
// 360-479 otherwise.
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

// Runs the four interrupt checks in order; any one that fires wins.
static inline bool emfa_battle_ck(classEMNPC_EX *pEm)
{
    unsigned char (*ck_tbl[4])(classEMNPC_EX *) = {
        emfa_wep_chg_ck, emfa_guard_ck, emfa_turn_ck, emfa_oiuchi_ck
    };
    unsigned char i;

    for (i = 0; i < 4; i++) {
        if (ck_tbl[i](pEm)) {
            return true;
        }
    }
    return false;
}

void emfa_battle_wep_r(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;
    classWEAPON *pWep;
    unsigned char result;

    if (emfa_battle_ck(pEm)) {
        return;
    }
    if (pFree->mLook == 0) {
        return;
    }
    result = 0;
    pWep = emfa_search_wep(pEm, 2000.0f, emfa_wep_type_ck(pEm));
    if (pWep) {
        result = 1;
    }
    if (result) {
        pFree->mpWep = pWep;
        emfa_mode_set(pEm, 41);
        return;
    }
    if (pFree->mTimer) {
        emfa_mode_set(pEm, 2);
        return;
    }
    if (!(pEm->mpTgt->mCondition2 & 8)) {
        switch (pEm->m51c->mKind) {
        case 0:
        case 45:
            emfa_mode_set(pEm, 16);
            break;
        case 1:
        case 212:
            if (RAND_STEP() & 1) {
                emfa_mode_set(pEm, 17);
            } else {
                emfa_mode_set(pEm, 25);
            }
            break;
        default:
            if (RAND_STEP() & 1) {
                emfa_mode_set(pEm, 36);
            } else {
                emfa_mode_set(pEm, 37);
            }
            break;
        }
    } else {
        emfa_mode_set(pEm, 2);
    }
    switch (pFree->mRange) {
    case 3:
        pFree->mTimer = RAND_STEP() % 120 + 120;
        break;
    case 4:
        pFree->mTimer = RAND_STEP() % 120 + 30;
        break;
    default:
        pFree->mTimer = RAND_STEP() % 120 + 360;
        break;
    }
}

#endif
