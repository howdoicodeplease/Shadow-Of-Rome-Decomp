// Recovered from emfa.cpp: emfa_move0_normal at 0x408e30, 96 bytes.

#ifndef RECOVERED_EMFA_MOVE0_NORMAL_CPP
#define RECOVERED_EMFA_MOVE0_NORMAL_CPP

class classEMNPC_EX;
typedef unsigned char (*Handler)(classEMNPC_EX*);

struct DispatchTable {
    Handler handlers[5];
};

extern "C" const DispatchTable retail_emfa_normal_dispatch;

void emfa_move0_normal(classEMNPC_EX* enemy)
{
    DispatchTable local = retail_emfa_normal_dispatch;
    unsigned char* state = reinterpret_cast<unsigned char*>(enemy) + 2464;
    const int index = static_cast<int>(reinterpret_cast<unsigned char*>(enemy)[1848]);
    Handler selected = local.handlers[index];
    if (selected(enemy) != 0) {
        state[22] = 1;
    }
}

#endif
