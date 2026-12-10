// Recovered from em22.cpp: em22_special at 0x356f70, 104 bytes.
// local function-pointer table initializer; .data pinned to the retail initializer

#ifndef RECOVERED_EM22_SPECIAL_CPP
#define RECOVERED_EM22_SPECIAL_CPP

class classEMNPC_EX { public: char pad[22]; unsigned char mRno2; char pad2[1849-23]; char mSpecial_end; };
int em22_guard(classEMNPC_EX* pEm);
int em22_chohatsu(classEMNPC_EX* pEm);
int em22_pick_up_wep(classEMNPC_EX* pEm);
int em22_no_action(classEMNPC_EX* pEm);
void em22_special(classEMNPC_EX* pEm)
{
    int (*em22_special_tbl[7])(classEMNPC_EX*) = {
        em22_guard, em22_chohatsu, em22_chohatsu, em22_pick_up_wep,
        em22_chohatsu, em22_chohatsu, em22_no_action,
    };
    if (em22_special_tbl[pEm->mRno2 - 34](pEm)) {
        pEm->mSpecial_end = 1;
    }
}

#endif
