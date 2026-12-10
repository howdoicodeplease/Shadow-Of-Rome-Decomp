// Recovered from em47.cpp: em47_damage_set at 0x3d06a0, 400 bytes.
// switch cases in reverse compare order

// em47_damage_set at 0x3d06a0, 400 bytes.

#ifndef RECOVERED_EM47_DAMAGE_SET_CPP
#define RECOVERED_EM47_DAMAGE_SET_CPP

struct EM47_FREE {
    unsigned char m0;
};

class classEMNPC_EX {
public:
    char pad0[0x10];
    unsigned char m10;
    char pad11[0x71e - 0x11];
    unsigned char m71e;
    char pad71f[0x733 - 0x71f];
    signed char m733;
    char pad734[0x9a0 - 0x734];
    EM47_FREE mFree;
};

void Human_damage_set_prepare(classEMNPC_EX *);
void Human_fake_attack_check(classEMNPC_EX *);

int em47_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    EM47_FREE *pFree;

    pEm->m733 = -1;
    pFree = &pEm->mFree;
    if (pEm->m10) {
        pFree->m0 = 1;
        return 0;
    }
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
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
