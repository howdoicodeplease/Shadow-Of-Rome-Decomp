// Recovered from em2e.cpp: em2e_move at 0x379660, 248 bytes.

// Recovered from em2e.cpp: em2e_move at 0x379660, 248 bytes.
// em2e (bird handler) per-frame update: prepares battle state, runs the
// think routine for the current mode, then the action routine for the
// current action range (move below 32, attack below 48, special otherwise),
// checks the bird supply, and with two or more birds out raises condition
// bit 48.

#ifndef RECOVERED_EM2E_MOVE_CPP
#define RECOVERED_EM2E_MOVE_CPP

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2; // +0x16
    unsigned char _pad_17[25];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[1792];
    unsigned char mEmnpc_rno0; // +0x738
    unsigned char _pad_739[691];
    unsigned char mBird_num; // +0x9ec
};

void em2e_battle_prepare(classEMNPC_EX *);
unsigned char em2e_bird_suplly_ck(classEMNPC_EX *);
void em2e_init(classEMNPC_EX *pEm);
void em2e_battle_wep(classEMNPC_EX *pEm);
void em2e_battle_no_wep(classEMNPC_EX *pEm);
void em2e_battle_wep_pole(classEMNPC_EX *pEm);
void em2e_battle_no_wep_pole(classEMNPC_EX *pEm);
void em2e_battle_burn(classEMNPC_EX *pEm);
void em2e_move00(classEMNPC_EX *pEm);
void em2e_attack(classEMNPC_EX *pEm);
void em2e_special(classEMNPC_EX *pEm);

void em2e_move(classEMNPC_EX *pEm)
{
    void (*em2e_think_tbl[6])(classEMNPC_EX *) = {
        em2e_init, em2e_battle_wep, em2e_battle_no_wep,
        em2e_battle_wep_pole, em2e_battle_no_wep_pole, em2e_battle_burn,
    };
    void (*act_tbl[3])(classEMNPC_EX *) = {
        em2e_move00, em2e_attack, em2e_special,
    };
    unsigned char act_tbl_no;

    em2e_battle_prepare(pEm);
    em2e_think_tbl[pEm->mEmnpc_rno0](pEm);
    if (pEm->mRno2 < 32) {
        act_tbl_no = 0;
    } else if (pEm->mRno2 < 48) {
        act_tbl_no = 1;
    } else {
        act_tbl_no = 2;
    }
    act_tbl[act_tbl_no](pEm);
    em2e_bird_suplly_ck(pEm);
    if (pEm->mBird_num > 1) {
        pEm->mCondition2 |= 0x1000000000000UL;
    }
}

#endif
