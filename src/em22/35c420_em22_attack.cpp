// Recovered from em22.cpp: em22_attack at 0x35c420, 120 bytes.
// local function-pointer table initializer; .data pinned to the retail initializer

#ifndef RECOVERED_EM22_ATTACK_CPP
#define RECOVERED_EM22_ATTACK_CPP

class classEMNPC_EX { public: char pad[22]; unsigned char mRno2; char pad2[1849-23]; char mMove_end; };
int em22_attack_combo_1(classEMNPC_EX* pEm);
int em22_attack_combo_2_aux(classEMNPC_EX* pEm);
int em22_attack_combo_3(classEMNPC_EX* pEm);
int em22_attack_combo_4(classEMNPC_EX* pEm);
int em22_attack_sword(classEMNPC_EX* pEm);
int em22_dash_straight(classEMNPC_EX* pEm);
int em22_attack_stomp(classEMNPC_EX* pEm);
int em22_no_action(classEMNPC_EX* pEm);
int em22_fake_attack(classEMNPC_EX* pEm);
int em22_catch(classEMNPC_EX* pEm);
int em22_mount_punch(classEMNPC_EX* pEm);
int em22_astride_dash(classEMNPC_EX* pEm);
int em22_plead_life(classEMNPC_EX* pEm);
int em22_attack_avoid(classEMNPC_EX* pEm);
int em22_attack_combo_6(classEMNPC_EX* pEm);
int em22_attack_throw(classEMNPC_EX* pEm);
int em22_attack_sword2(classEMNPC_EX* pEm);
void em22_attack(classEMNPC_EX* pEm)
{
    int (*em22_attack_tbl[18])(classEMNPC_EX*) = {
        em22_attack_combo_1, em22_attack_combo_2_aux, em22_attack_combo_3, em22_attack_combo_4, em22_attack_sword, em22_dash_straight, em22_attack_stomp, em22_no_action, em22_fake_attack, em22_catch, em22_mount_punch, em22_astride_dash, em22_mount_punch, em22_plead_life, em22_attack_avoid, em22_attack_combo_6, em22_attack_throw, em22_attack_sword2,
    };
    if (em22_attack_tbl[pEm->mRno2 - 15](pEm)) {
        pEm->mMove_end = 1;
    }
}

#endif
