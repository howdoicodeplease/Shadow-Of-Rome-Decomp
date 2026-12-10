// Recovered from em49.cpp: em49_damage_set at 0x3cb790, 328 bytes.
// switch cases in reverse compare order

// em49_damage_set at 0x3cb790, 328 bytes.

#ifndef RECOVERED_EM49_DAMAGE_SET_CPP
#define RECOVERED_EM49_DAMAGE_SET_CPP

class classEMNPC_EX {
public:
    char pad0[0x733];
    signed char m733;
    char pad734[4];
    int m738;
};

void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);

int em49_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    pEm->m733 = -1;
    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 10:
    case 11:
    case 12:
        Human_com_damage_set(pEm, 75, 0, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 8:
        break;
    case 9:
        break;
    case 6:
        break;
    case 7:
        break;
    case 17:
        return 0;
    case 13:
        break;
    case 32:
        break;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
