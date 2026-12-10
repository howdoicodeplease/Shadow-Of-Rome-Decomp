// Recovered from em22.cpp: em22_battle_wep at 0x35f6d0, 652 bytes.
// em22_battle_wep

#ifndef RECOVERED_EM22_BATTLE_WEP_CPP
#define RECOVERED_EM22_BATTLE_WEP_CPP

// Recovered from em22.cpp: em22_battle_wep at 0x35f6d0, 652 bytes. The
// em22 enemy's armed battle think. It runs six checks in order and stops at
// the first that takes over. Below a third of its life it switches once to
// battle state 28. Without its own weapon (id 188) it switches to state
// 12; when its target is down it runs the target-down think; otherwise it
// runs the battle step for its current mode.

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;             // +0x30
};

struct EM22_FREE {
    unsigned char _pad_0[0x1f];
    unsigned char m1f;                     // +0x1f
    unsigned char _pad_20[0x2c - 0x20];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char _pad_36[0x38 - 0x36];
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[0x380 - 0x18];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                       // +0x9a0
};

void em22_battle_wep00(classEMNPC_EX * pEm);
void em22_battle_wep01(classEMNPC_EX * pEm);
void em22_battle_wep02(classEMNPC_EX * pEm);
int em22_mode_chg_ck(classEMNPC_EX * pEm);
int em22_route_ck(classEMNPC_EX * pEm);
int em22_turn_ck(classEMNPC_EX * pEm);
int em22_counter_ck(classEMNPC_EX * pEm);
int em22_guard_ck(classEMNPC_EX * pEm);
int em22_wep_ck(classEMNPC_EX * pEm);
extern "C" void em22_battle_target_down(classEMNPC_EX *);

typedef int (*EM22_CK_FUNC)(classEMNPC_EX *);

static inline bool em22_ck_tbl_exec(EM22_CK_FUNC * tbl, int num, classEMNPC_EX * pEm)
{
    int i;
    for (i = 0; i < num; i++) {
        if (tbl[i](pEm)) {
            return true;
        }
    }
    return false;
}

// Leaves the battle think for battle state `no`.
static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = 0;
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

void em22_battle_wep(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;
    unsigned char mode;
    classWEAPON * pWep;
    void (*em22_think_tbl[3])(classEMNPC_EX *) = {
        em22_battle_wep00,
        em22_battle_wep01,
        em22_battle_wep02,
    };
    EM22_CK_FUNC ck_tbl[6] = {
        em22_mode_chg_ck, em22_route_ck, em22_turn_ck,
        em22_counter_ck, em22_guard_ck, em22_wep_ck,
    };

    if (em22_ck_tbl_exec(ck_tbl, 6, pEm)) {
        return;
    }
    if (!pEm->mEmnpc_rno1) {
        return;
    }
    if (!pFree->m1f && pEm->mLife < pEm->mLife_max / 3) {
        pFree->m1f = 1;
        em22_battle_mode_set(pEm, 28);
        return;
    }
    if ((pWep = pEm->mpWeapon[0])) {
        if (pWep->mId == 188) {
            mode = 1;
        } else {
            mode = 0;
        }
    } else {
        mode = 1;
    }
    if (pEm->mpTarget && (pEm->mpTarget->mCondition2 & 8)) {
        mode = 2;
    }
    switch (mode) {
    case 0:
        em22_battle_mode_set(pEm, 12);
        break;
    case 1:
        em22_think_tbl[pEm->mEmnpc_rno2](pEm);
        break;
    case 2:
        em22_battle_target_down(pEm);
        break;
    }
}

#endif
