// Recovered from em36.cpp: em36_damage_set at 0x332f70, 248 bytes.
// switch cases in reverse compare order

// em36_damage_set at 0x332f70, 248 bytes.

#ifndef RECOVERED_EM36_DAMAGE_SET_CPP
#define RECOVERED_EM36_DAMAGE_SET_CPP

class classEMNPC_CORE {
public:
    char pad0[0x71e];
    unsigned char m71e;
};

int em36_damage_set(classEMNPC_CORE *pEm, int dmg_id)
{
    switch (dmg_id) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 15:
        pEm->m71e = 3;
        break;
    case 16:
        break;
    case 18:
        break;
    case 19:
        break;
    case 20:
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
    case 32:
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
