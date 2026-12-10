// Recovered from em00.cpp: em00_dead_reaction_set at 0x19a4d0, 492 bytes.
// inline_miner clean C

#ifndef RECOVERED_EM00_DEAD_REACTION_SET_CPP
#define RECOVERED_EM00_DEAD_REACTION_SET_CPP

// em00_dead_reaction_set at 0x19a4d0 (em00.cpp): the em00 version of
// em01_dead_reaction_set. A chop death picks a part to cut off; with none
// left the enemy just drops (status 3, timer 6) and the call returns 1.

class classEMNPC_CORE {
public:
    char pad0[0x30];
    unsigned long m30;
    char pad1[0x4c8 - 0x38];
    unsigned char m4c8;
    char pad2[0x4cd - 0x4c9];
    unsigned char m4cd;
    char pad3[0x6e8 - 0x4ce];
    unsigned int m6e8;
    char pad4[0x71e - 0x6ec];
    unsigned char m71e;
    char pad5[0x738 - 0x71f];
    int m738;
    int dead_chop_type_get(void);
    void dead_chop_set(int type, unsigned int bit);
    void chop_parts_disp_off2(void);
};
class classEMNPC_EX : public classEMNPC_CORE {
};

int em00_dead_reaction_set(classEMNPC_EX *pEm, int dmg_id)
{
    int chop_id;
    unsigned int mask;

    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 15:
        chop_id = pEm->dead_chop_type_get();
        if (chop_id == -1) {
            pEm->m71e = 3;
            pEm->m4c8 = 0;
            pEm->m4cd = 10;
            pEm->m738 = 6;
            return 1;
        }
        pEm->m30 |= 0x4000000000ULL;
        switch (chop_id) {
        case 0:
            mask = 4;
            break;
        case 1:
            mask = 1;
            break;
        case 2:
            mask = 2;
            break;
        case 3:
            mask = 15;
            break;
        }
        pEm->dead_chop_set(chop_id, pEm->m6e8 & mask);
        pEm->m6e8 &= ~mask;
        pEm->chop_parts_disp_off2();
        pEm->m4cd = 10;
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 16:
    case 18:
    case 19:
    case 20:
    case 8:
    case 9:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
    case 32:
    case 128:
        break;
    }
    return 0;
}

#endif
