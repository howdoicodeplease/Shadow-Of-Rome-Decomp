// Recovered from npc11.cpp: npc11_damage_set at 0x3d2540, 1072 bytes.
// group3 clean C

#ifndef RECOVERED_NPC11_DAMAGE_SET_CPP
#define RECOVERED_NPC11_DAMAGE_SET_CPP

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x4c8];
    signed char m4c8;
    unsigned char _pad_4c9[4];
    signed char m4cd;
    unsigned char _pad_4ce[0x71e - 0x4ce];
    unsigned char m71e;
    unsigned char _pad_71f[0x738 - 0x71f];
    unsigned int m738;
    int fall_start(void);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int Human_fake_attack_check(classEMNPC_EX *);
void Human_damage_set_prepare(classEMNPC_EX *);

#define FALL_CK() if (pNpc->m4c8 != 0) { pNpc->fall_start(); return 0; }

int npc11_damage_set(classEMNPC_EX *pNpc, int dmg_id)
{
    switch (dmg_id) {
    case 0:
        FALL_CK();
        pNpc->m4cd = 10;
        pNpc->m738 = 0xa000000;
        break;
    case 1:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 2:
        FALL_CK();
        pNpc->m71e = 3;
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000001;
        break;
    case 3:
        FALL_CK();
        pNpc->m71e = 3;
        Human_fake_attack_check(pNpc);
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000001;
        break;
    case 4:
        FALL_CK();
        pNpc->m71e = 3;
        Human_fake_attack_check(pNpc);
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000001;
        break;
    case 5:
        pNpc->m71e = 3;
        break;
    case 15:
        FALL_CK();
        pNpc->m71e = 3;
        Human_fake_attack_check(pNpc);
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000001;
        break;
    case 16:
    case 17:
        break;
    case 18:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 19:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 20:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 8:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 9:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 6:
    case 7:
        break;
    case 10:
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 11:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 12:
        FALL_CK();
        pNpc->m4cd = -1;
        pNpc->m738 = 0xa000000;
        break;
    case 13:
    case 32:
    case 128:
        break;
    }
    Human_damage_set_prepare(pNpc);
    return 1;
}

#endif
