// Recovered from em03.cpp: em03_dead_reaction_set at 0x34bc00, 516 bytes.

#ifndef RECOVERED_EM03_DEAD_REACTION_SET_CPP
#define RECOVERED_EM03_DEAD_REACTION_SET_CPP

class classEMNPC_CORE {
public:
    char pad0[0x30];
    unsigned long m30;
    char pad1[0x46e - 0x38];
    unsigned char m46e;
    char pad2[0x4cd - 0x46f];
    unsigned char m4cd;
    char pad3[0x6e8 - 0x4ce];
    unsigned int m6e8;
    char pad4[0x71e - 0x6ec];
    unsigned char m71e;
    char pad5[0x738 - 0x71f];
    int m738;
    char pad6[0x75a - 0x73c];
    short m75a;
    int dead_chop_type_get(void);
    void dead_chop_set(int type, unsigned int bit);
    void chop_parts_disp_off2(void);
};
class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_com_damage_set(classEMNPC_EX *pEm, int a, int b, int c, int d, int e);

int em03_dead_reaction_set(classEMNPC_EX *pEm, int dmg_id)
{
    int type;
    unsigned int bit;

    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 15:
        type = pEm->dead_chop_type_get();
        if (type == -1) {
            pEm->m71e = 3;
            Human_com_damage_set(pEm, 53, pEm->m46e % 3, pEm->m75a, 10, 0);
            pEm->m738 = 0;
            return 1;
        }
        pEm->m30 |= 0x4000000000ULL;
        switch (type) {
        case 0:
            bit = 4;
            break;
        case 1:
            bit = 1;
            break;
        case 2:
            bit = 2;
            break;
        case 3:
            bit = 15;
            break;
        }
        pEm->dead_chop_set(type, pEm->m6e8 & bit);
        pEm->m6e8 &= ~bit;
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
