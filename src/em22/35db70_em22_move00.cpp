// Recovered from em22.cpp: em22_move00 at 0x35db70, 112 bytes.
// local function-pointer table initializer; .data pinned to the retail initializer

#ifndef RECOVERED_EM22_MOVE00_CPP
#define RECOVERED_EM22_MOVE00_CPP

class classEMNPC_EX { public: char pad[22]; unsigned char mRno2; char pad2[1849-23]; char mMove_end; };
int em22_wait(classEMNPC_EX* pEm);
int em22_walk(classEMNPC_EX* pEm);
int em22_run(classEMNPC_EX* pEm);
int em22_turn(classEMNPC_EX* pEm);
int em22_step(classEMNPC_EX* pEm);
int em22_avoid(classEMNPC_EX* pEm);
int em22_move_sword_attack(classEMNPC_EX* pEm);
int em22_move_around(classEMNPC_EX* pEm);
int em22_round_route(classEMNPC_EX* pEm);
void em22_move00(classEMNPC_EX* pEm)
{
    int (*em22_move_tbl[14])(classEMNPC_EX*) = {
        em22_wait, em22_walk, em22_run, em22_turn,
        em22_step, em22_step, em22_step, em22_step,
        em22_wait, em22_walk, em22_avoid, em22_move_sword_attack,
        em22_move_around, em22_round_route,
    };
    if (em22_move_tbl[pEm->mRno2](pEm)) {
        pEm->mMove_end = 1;
    }
}

#endif
