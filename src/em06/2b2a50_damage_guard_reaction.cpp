#ifndef RECOVERED_C_EM06_DAMAGE_GUARD_REACTION_CPP
#define RECOVERED_C_EM06_DAMAGE_GUARD_REACTION_CPP

// Recovered from em06.cpp: damage_guard_reaction at 0x2b2a50, 136 bytes.
// On the first call (m739 clear) it starts the guard damage reaction with
// com_damage_init(29, m73b, 0, 0, 0), sets m4cd = -1 and bumps m739.
// When com_damage_move() reports an active damage it masks m71d with 0x3f,
// clears m4cd and calls EMNPC_CORE::move_start(1).
//
// `m4cd = 0;` must precede the move_start call so MWCC puts it in the jal
// delay; the source order with the call first schedules the m71d store
// there instead.

class classCHARACTER {
public:
    void com_damage_init(int id, int type, int timer, int muteki_flag,
                         signed char kind);
    int com_damage_move();
};

class classEMNPC_CORE {
public:
    void move_start(int flag);
};

class classEMNPC_EX {
public:
    char pad0[0x4cd];
    signed char m4cd;
    char pad1[0x71d - 0x4ce];
    unsigned char m71d;
    char pad2[0x739 - 0x71e];
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
};

void damage_guard_reaction(classEMNPC_EX *pEm)
{
    if (pEm->m739 == 0) {
        ((classCHARACTER *)pEm)->com_damage_init(29, pEm->m73b, 0, 0, 0);
        pEm->m4cd = -1;
        pEm->m739++;
    }
    if (((classCHARACTER *)pEm)->com_damage_move() != 0) {
        pEm->m71d &= 0x3f;
        pEm->m4cd = 0;
        ((classEMNPC_CORE *)pEm)->move_start(1);
    }
}

#endif
