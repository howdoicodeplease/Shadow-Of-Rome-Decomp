// Recovered from em2e.cpp: em2e_move00 at 0x375fb0, 80 bytes.

#ifndef RECOVERED_EM2E_MOVE00_CPP
#define RECOVERED_EM2E_MOVE00_CPP

class classEMNPC_EX;
typedef void (*Handler)(classEMNPC_EX*);

struct DispatchTable {
    __int128 storage[3];
};

extern "C" const DispatchTable retail_dispatch_table;

void em2e_move00(classEMNPC_EX* enemy)
{
    DispatchTable local = retail_dispatch_table;
    const unsigned int index = reinterpret_cast<unsigned char*>(enemy)[22];
    reinterpret_cast<Handler*>(&local)[index](enemy);
}

#endif
