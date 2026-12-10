// Recovered from emf3.cpp: emf3_move at 0x3be150, 192 bytes.
// think and move tables are local initializers (--data)

#ifndef RECOVERED_EMF3_MOVE_CPP
#define RECOVERED_EMF3_MOVE_CPP

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char m16;
    unsigned char _pad_17[0x738 - 0x17];
    unsigned char m738;
};

void emf3_init(classEMNPC_EX* pEm);
void emf3_battle_wep(classEMNPC_EX* pEm);
void emf3_battle_no_wep(classEMNPC_EX* pEm);
void emf3_battle_burn(classEMNPC_EX* pEm);
void emf3_move00(classEMNPC_EX* pEm);
void emf3_attack(classEMNPC_EX* pEm);
void emf3_special(classEMNPC_EX* pEm);
void emf3_target_info_get(classEMNPC_EX* pEm);

void emf3_move(classEMNPC_EX* pEm)
{
    void (*emf3_think_tbl[4])(classEMNPC_EX*) = {
        emf3_init, emf3_battle_wep, emf3_battle_no_wep, emf3_battle_burn,
    };
    unsigned char act_tbl_no;
    void (*emf3_move_tbl[3])(classEMNPC_EX*) = {
        emf3_move00, emf3_attack, emf3_special,
    };
    emf3_target_info_get(pEm);
    emf3_think_tbl[pEm->m738](pEm);
    if (pEm->m16 < 32) {
        act_tbl_no = 0;
    }
    else if (pEm->m16 < 48) {
        act_tbl_no = 1;
    }
    else {
        act_tbl_no = 2;
    }
    emf3_move_tbl[act_tbl_no](pEm);
}

#endif
