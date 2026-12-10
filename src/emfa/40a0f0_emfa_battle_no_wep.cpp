#ifndef RECOVERED_EMFA_BATTLE_NO_WEP_CPP
#define RECOVERED_EMFA_BATTLE_NO_WEP_CPP

// Recovered from emfa.cpp: emfa_battle_no_wep at 0x40a0f0, 700 bytes.
// Battle think for an unarmed emfa. The four checks (weapon change, guard,
// turn, follow-up attack) run first and win if any fires. Otherwise, while
// it is allowed to look, it goes for a weapon within 2000 when one fits
// (mode 41), waits while the timer runs (mode 2), and otherwise restarts
// the timer and picks a move: close in it picks one of two at random by
// whether it holds a left-hand weapon, far out it closes in and waits
// 180 to 359 frames.
//
// emfa_wep_type_ck is a static in the same file: the compiler sees that it
// leaves a0 alone, so pEm stays in a0 for emfa_search_wep (same-file build).

class classWEAPON;
class classEMNPC_CORE;

struct WEP {
    char pad[0x4e8];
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
};

class classEMNPC_EX {
public:
    char pad0[0x51c];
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

void emfa_battle_no_wep(classEMNPC_EX *pEm)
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
    pFree->mTimer = 180;
    if (pFree->mDist < 250.0f) {
        if (pEm->m520) {
            if (RAND_STEP() & 1) {
                emfa_mode_set(pEm, 34);
            } else {
                emfa_mode_set(pEm, 33);
            }
        } else {
            if (RAND_STEP() & 1) {
                emfa_mode_set(pEm, 26);
            } else {
                emfa_mode_set(pEm, 27);
            }
        }
    } else {
        if (pEm->m520) {
            emfa_mode_set(pEm, 33);
        } else {
            emfa_mode_set(pEm, 27);
        }
        pFree->mTimer = RAND_STEP() % 180 + 180;
    }
}

#endif
