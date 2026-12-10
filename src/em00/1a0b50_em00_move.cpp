#ifndef RECOVERED_EM00_MOVE_CPP
#define RECOVERED_EM00_MOVE_CPP

// Recovered from em00.cpp: em00_move at 0x1a0b50, 152 bytes.
// When the EM00 free area's helmet_nobreak_flag is set and the extra weapon
// slot at +0x544 is present, sets bit 36 and clears bit 32 in that weapon's
// mWep_equip_flag, then clears the flag.  Finally starts the demo when
// Colosseum::end_demo_check reports it.
//
// The weapon must be reached through the mpWep member: a raw cast makes MWCC
// CSE the field address into an extra addiu instead of reloading 0x544(s0).

class classWEAPON;
class classCOLOSSEUM;
class classEMNPC_CORE;

struct EM00_FREE {
    char pad0[0x30];
    signed char helmet_nobreak_flag;
};

class classEMNPC_EX {
public:
    char pad0[0x544];
    classWEAPON *mpWep;
    char pad1[0x9a0 - 0x548];
    EM00_FREE mEmnpc_free;
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_equip_flag;
};

class classCOLOSSEUM {
public:
    int end_demo_check();
};

class classEMNPC_CORE {
public:
    int demo_start();
};

extern classCOLOSSEUM Colosseum;

void em00_move(classEMNPC_EX *pEm)
{
    EM00_FREE *pFree = &pEm->mEmnpc_free;

    if (pFree->helmet_nobreak_flag != 0) {
        if (pEm->mpWep != 0) {
            pEm->mpWep->mWep_equip_flag |= 0x1000000000UL;
            pEm->mpWep->mWep_equip_flag &= ~0x100000000UL;
            pFree->helmet_nobreak_flag = 0;
        }
    }
    if (Colosseum.end_demo_check() != 0)
        ((classEMNPC_CORE *)pEm)->demo_start();
}

#endif
