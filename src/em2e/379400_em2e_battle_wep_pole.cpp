// Recovered from em2e.cpp: em2e_battle_wep_pole at 0x379400, 252 bytes.
// big10 clean C

#ifndef RECOVERED_EM2E_BATTLE_WEP_POLE_CPP
#define RECOVERED_EM2E_BATTLE_WEP_POLE_CPP

// Sibling clone of em2e_battle_wep (0x379500) onto em2e_battle_wep_pole (0x379400) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from em2e.cpp: em2e_battle_wep_pole at 0x379500, 252 bytes.

// Recovered from em2e.cpp: em2e_battle_wep_pole at 0x379500, 252 bytes.
// Armed battle think routine: runs the six checks in order and stops at the
// first that takes over. If none did and the battle is running, it searches
// for a target (the first frame only sets the searched flag) and runs the
// battle step for the current state.

#ifndef RECOVERED_EM2E_BATTLE_WEP_CPP
#define RECOVERED_EM2E_BATTLE_WEP_CPP

class EM2E_FREE {
public:
    unsigned char _pad_0[0x32];
    unsigned char mSearch;      // +0x32
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1849];
    unsigned char mEmnpc_rno1;  // +0x739
    unsigned char mEmnpc_rno2;  // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM2E_FREE mFree;            // +0x9a0
};

unsigned char em2e_search_target(classEMNPC_EX *);
unsigned char em2e_battle_mode_ck(classEMNPC_EX *pEm);
unsigned char em2e_pole_down_ck(classEMNPC_EX *pEm);
void em2e_battle_wep_pole00(classEMNPC_EX *pEm);
unsigned char em2e_pole_up_ck(classEMNPC_EX *pEm);
unsigned char em2e_turn_ck(classEMNPC_EX *pEm);
unsigned char em2e_area_search_ck(classEMNPC_EX *pEm);
unsigned char em2e_guard_ck(classEMNPC_EX *pEm);
unsigned char em2e_battle_timer_ck(classEMNPC_EX *pEm);
void em2e_battle_wep00(classEMNPC_EX *pEm);

typedef unsigned char (*EM2E_CK_FUNC)(classEMNPC_EX *);

static inline unsigned char em2e_ck_tbl_exec(EM2E_CK_FUNC *tbl, int num, classEMNPC_EX *pEm)
{
    int i;
    for (i = 0; i < num; i++) {
        if (tbl[i](pEm)) {
            return 1;
        }
    }
    return 0;
}

void em2e_battle_wep_pole(classEMNPC_EX *pEm)
{
    void (*em2e_battle_wep_jmp_tbl[1])(classEMNPC_EX *) = {
        em2e_battle_wep_pole00,
    };
    EM2E_CK_FUNC ck_tbl[3] = {
        em2e_pole_down_ck, em2e_battle_mode_ck, em2e_guard_ck,
    };
    EM2E_FREE *pFree = &pEm->mFree;

    if (em2e_ck_tbl_exec(ck_tbl, 3, pEm)) {
        return;
    }
    if (pEm->mEmnpc_rno1 == 0) {
        return;
    }
    if (pFree->mSearch) {
        em2e_search_target(pEm);
    } else {
        pFree->mSearch = 1;
    }
    em2e_battle_wep_jmp_tbl[pEm->mEmnpc_rno2](pEm);
}

#endif

#endif
