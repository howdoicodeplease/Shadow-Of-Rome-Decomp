// Recovered from em22.cpp: em22_move at 0x35fbf0, 192 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from em22.cpp: em22_move at 0x35fbf0, 192 bytes.
// Local dispatch tables; .sdata/.data pinned to the retail initializers.
// Verified byte-exact (0 words, 192/192 bytes) 2026-12-05. Not registered.
// Build recipe: -sdatathreshold=8, gp 0x4b8a70, sdata 0x4b1600, data 0x472d40.

#ifndef RECOVERED_EM22_MOVE_CPP
#define RECOVERED_EM22_MOVE_CPP

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x738 - 0x17];
    unsigned char mEmnpc_rno0;      // +0x738
};

extern "C" void em22_get_info(classEMNPC_EX *);
extern "C" unsigned char em22_event_ck(classEMNPC_EX *);
extern "C" void em22_init(classEMNPC_EX *);
extern "C" void em22_battle_wep(classEMNPC_EX *);
extern "C" void em22_move00(classEMNPC_EX *);
extern "C" void em22_attack(classEMNPC_EX *);
extern "C" void em22_special(classEMNPC_EX *);

void em22_move(classEMNPC_EX * pEm)
{
    void (*em22_think_tbl[2])(classEMNPC_EX *) = {
        em22_init, em22_battle_wep,
    };
    void (*em22_move_tbl[3])(classEMNPC_EX *) = {
        em22_move00, em22_attack, em22_special,
    };
    unsigned char no;

    em22_get_info(pEm);
    em22_think_tbl[pEm->mEmnpc_rno0](pEm);

    if (pEm->mRno2 < 14) {
        no = 0;
    } else if (pEm->mRno2 < 33) {
        no = 1;
    } else {
        no = 2;
    }
    em22_move_tbl[no](pEm);
    em22_event_ck(pEm);
}

#endif
