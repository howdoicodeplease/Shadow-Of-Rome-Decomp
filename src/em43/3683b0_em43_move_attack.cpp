// Recovered from em43.cpp: em43_move_attack at 0x3683b0, 96 bytes.

#ifndef RECOVERED_EM43_MOVE_ATTACK_CPP
#define RECOVERED_EM43_MOVE_ATTACK_CPP

class classEMNPC_EX;
typedef int (*Handler)(classEMNPC_EX*);

struct DispatchTable {
    Handler handlers[5];
};

extern "C" const DispatchTable retail_em43_attack_dispatch;

void em43_move_attack(classEMNPC_EX* enemy)
{
    DispatchTable local = retail_em43_attack_dispatch;
    unsigned char* state = reinterpret_cast<unsigned char*>(enemy) + 2464;
    const int index = static_cast<int>(reinterpret_cast<unsigned char*>(enemy)[1848]) - 5;
    Handler selected = local.handlers[index];
    if (selected(enemy) != 0) {
        state[69] = 1;
    }
}

#endif
