// Recovered from em2a.cpp: em2a_damage_set at 0x36a1f0, 384 bytes.
// switch cases in reverse compare order

// em2a_damage_set at 0x36a1f0, 384 bytes.

#ifndef RECOVERED_EM2A_DAMAGE_SET_CPP
#define RECOVERED_EM2A_DAMAGE_SET_CPP

class classEMNPC_EX {
public:
    char pad0[0x71e];
    unsigned char m71e;
};

void Human_damage_set_prepare(classEMNPC_EX *);
void Human_fake_attack_check(classEMNPC_EX *);

int em2a_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    Human_damage_set_prepare(pEm);
    switch (dmg_id) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 3:
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 4:
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 15:
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 16:
        break;
    case 17:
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
