// Recovered from emfa.cpp: emfa_move0_attack at 0x408db0, 128 bytes.
// local function-pointer table initializer; .data pinned to the retail initializer

#ifndef RECOVERED_EMFA_MOVE0_ATTACK_CPP
#define RECOVERED_EMFA_MOVE0_ATTACK_CPP

struct EMFA_FREE { char pad[22]; unsigned char mEnd; };
class classEMNPC_EX { public: char pad[1848]; unsigned char mAtk_no; };
unsigned char emfa_move_gradius_attack(classEMNPC_EX* pEm);
unsigned char emfa_move_scimitar_attack_normal(classEMNPC_EX* pEm);
unsigned char emfa_move_great_sword_attack_normal(classEMNPC_EX* pEm);
unsigned char emfa_move_great_sword_attack_rush(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_normal(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_around(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_kick(classEMNPC_EX* pEm);
unsigned char emfa_move_sude_attack_seiken(classEMNPC_EX* pEm);
unsigned char emfa_move_fake_attack(classEMNPC_EX* pEm);
unsigned char emfa_move_scimitar_attack_around(classEMNPC_EX* pEm);
unsigned char emfa_move_sude_attack_tackle(classEMNPC_EX* pEm);
unsigned char emfa_move_sude_attack_jab(classEMNPC_EX* pEm);
unsigned char emfa_move_great_sword_attack_kiriage(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_rush(classEMNPC_EX* pEm);
unsigned char emfa_move_great_sword_attack_jump(classEMNPC_EX* pEm);
unsigned char emfa_move_attack_sitatuki(classEMNPC_EX* pEm);
unsigned char emfa_move_gradius_attack_rush(classEMNPC_EX* pEm);
unsigned char emfa_move_shield_attack_normal(classEMNPC_EX* pEm);
unsigned char emfa_move_shield_attack_tackle(classEMNPC_EX* pEm);
unsigned char emfa_move_great_sword_attack_tuki(classEMNPC_EX* pEm);
unsigned char emfa_move_mace_attack_normal(classEMNPC_EX* pEm);
unsigned char emfa_move_mace_attack_jump(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_normal2(classEMNPC_EX* pEm);
unsigned char emfa_move_spear_attack_avoid(classEMNPC_EX* pEm);
void emfa_move0_attack(classEMNPC_EX* pEm)
{
    EMFA_FREE* pFree = (EMFA_FREE*)((char*)pEm + 2464);
    unsigned char (*emfa_move_tbl[24])(classEMNPC_EX*) = {
        emfa_move_gradius_attack, emfa_move_scimitar_attack_normal, emfa_move_great_sword_attack_normal, emfa_move_great_sword_attack_rush, emfa_move_spear_attack_normal, emfa_move_spear_attack_around, emfa_move_spear_attack_kick, emfa_move_sude_attack_seiken, emfa_move_fake_attack, emfa_move_scimitar_attack_around, emfa_move_sude_attack_tackle, emfa_move_sude_attack_jab, emfa_move_great_sword_attack_kiriage, emfa_move_spear_attack_rush, emfa_move_great_sword_attack_jump, emfa_move_attack_sitatuki, emfa_move_gradius_attack_rush, emfa_move_shield_attack_normal, emfa_move_shield_attack_tackle, emfa_move_great_sword_attack_tuki, emfa_move_mace_attack_normal, emfa_move_mace_attack_jump, emfa_move_spear_attack_normal2, emfa_move_spear_attack_avoid,
    };
    unsigned char result = emfa_move_tbl[pEm->mAtk_no - 16](pEm);
    if (result) {
        pFree->mEnd = 1;
    }
}

#endif
