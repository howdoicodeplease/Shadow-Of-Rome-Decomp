#ifndef RECOVERED_EMF8_EMF8_DAMAGE_CPP
#define RECOVERED_EMF8_EMF8_DAMAGE_CPP

// Recovered from emf8.cpp: emf8_damage at 0x3c9c60, 84 bytes.
// Zeroes a one-entry local function-pointer table (MWCC lowers the {0}
// initializer to its inline byte-memset loop with the dead null check) and
// calls entry mEmnpc_rno0 with the enemy.  The DWARF record names the local
// emf8_damage_tbl, an array of one pointer to a subroutine type.
//
// The odd shape is retail's: a single null entry indexed by the byte at
// +0x738, dispatched with `lw v0,28(sp + idx*4); jalr v0`.

class classEMNPC_CORE {
public:
    char pad0[0x738];
    unsigned char mEmnpc_rno0;
};

typedef void (*EMF8_DAMAGE_FUNC)(classEMNPC_CORE *);

void emf8_damage(classEMNPC_CORE *pEm)
{
    EMF8_DAMAGE_FUNC emf8_damage_tbl[1] = { 0 };

    emf8_damage_tbl[pEm->mEmnpc_rno0](pEm);
}

#endif
