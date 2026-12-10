// Recovered from em29.cpp: em29_damage_set at 0x314bf0, 288 bytes.
// switch cases in reverse compare order

// em29_damage_set at 0x314bf0, 288 bytes.

#ifndef RECOVERED_EM29_DAMAGE_SET_CPP
#define RECOVERED_EM29_DAMAGE_SET_CPP

class classEMNPC_EX {
public:
    char pad0[0x71e];
    unsigned char m71e;
};

void Human_damage_set_prepare(classEMNPC_EX *);

int em29_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    Human_damage_set_prepare(pEm);
    switch (dmg_id) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        pEm->m71e = 3;
        break;
    case 3:
        pEm->m71e = 3;
        break;
    case 4:
        pEm->m71e = 3;
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 15:
        pEm->m71e = 3;
        break;
    case 16:
        break;
    case 8:
        break;
    case 9:
        break;
    case 6:
        break;
    case 7:
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
