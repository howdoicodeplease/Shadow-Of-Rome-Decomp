// Recovered from emfd.cpp: emfd_damage_set at 0x3ffc20, 428 bytes.
// exact; switch with reversed case order

#ifndef RECOVERED_EMFD_DAMAGE_SET_CPP
#define RECOVERED_EMFD_DAMAGE_SET_CPP

class classEMNPC_EX {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    char pad3[0x90 - 3];
    float mPos[4];
    char padA0[0x733 - 0xa0];
    signed char m733;
    char pad734[4];
    unsigned int m738;
};

void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
void Human_damage_set_prepare(classEMNPC_EX *);

int emfd_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    pEm->m733 = -1;
    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        Human_com_damage_set(pEm, 0x49, 0, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 16:
    case 17:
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
        Human_com_damage_set(pEm, 0x48, 0, 0, 10, 0);
        pEm->m738 = 0;
        se_call_setid_com(0x54c090e, (unsigned int)pEm, pEm->mRno1, pEm->mRno2, pEm->mPos, 0, 0, 0);
        break;
    case 5:
    case 15:
        Human_com_damage_set(pEm, 0x48, 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 13:
    case 32:
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
