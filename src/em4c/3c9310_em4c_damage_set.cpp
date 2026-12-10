// Recovered from em4c.cpp: em4c_damage_set at 0x3c9310, 416 bytes.
// switch cases in reverse compare order

// em4c_damage_set at 0x3c9310, 416 bytes.

#ifndef RECOVERED_EM4C_DAMAGE_SET_CPP
#define RECOVERED_EM4C_DAMAGE_SET_CPP

struct EM4C_FREE {
    short mSe_timer;
};

class classEMNPC_EX {
public:
    char pad0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    char pad3[0x90 - 3];
    float mPos[4];                  // +0x90
    char padA0[0x733 - 0xa0];
    signed char m733;
    char pad734[4];
    int m738;
    char pad73c[0x9a0 - 0x73c];
    EM4C_FREE mFree;                // +0x9a0
};

void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

int em4c_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    pEm->mFree.mSe_timer = 0;
    pEm->m733 = -1;
    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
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
        Human_com_damage_set(pEm, 72, 0, 0, 10, 0);
        pEm->m738 = 0;
        se_call_setid_com(0x054c090e, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        break;
    case 5:
    case 15:
        Human_com_damage_set(pEm, 72, 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 13:
        break;
    case 32:
        break;
    case 17:
        return 0;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
