// Recovered from emf5.cpp: emf5_damage_set at 0x39f980, 900 bytes.
// big10 clean C

#ifndef RECOVERED_EMF5_DAMAGE_SET_CPP
#define RECOVERED_EMF5_DAMAGE_SET_CPP

// emf5_damage_set  0x39f980  (900 bytes)
// from emf5.cpp.  Picks the damage reaction of the emf5 soldier for hit
// dmg_id (front/back from the hit direction), then prepares the damage.

class classEMNPC_EX {
public:
    unsigned char _pad_0[0xe0];
    float (*mpWmat)[4];                    // +0xe0
    unsigned char _pad_e4[0x468 - 0xe4];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char mCut_result;             // +0x46e
    unsigned char _pad_46f[0x665 - 0x46f];
    signed char m665;                      // +0x665
    short m666;                            // +0x666
    unsigned char _pad_668[0x71e - 0x668];
    unsigned char m71e;                    // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    int m738;                              // +0x738
    unsigned char _pad_73c[0x75a - 0x73c];
    short m75a;                            // +0x75a
};

extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" int Dir_base_get2(float (*)[4], int, int);
extern "C" int Human_fake_attack_check(classEMNPC_EX *);

static inline void dmg_set(classEMNPC_EX *pEm, int no, int timer, int t)
{
    int dir = Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1;
    Human_com_damage_set(pEm, no, dir, timer, t, 0);
}

int emf5_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    switch (dmg_id) {
    case 0:
        Human_com_damage_set(pEm, 0, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 1:
        Human_com_damage_set(pEm, 1, Dir_base_get2(pEm->mpWmat, pEm->mDamage_dir, pEm->mCut_result) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 2:
        dmg_set(pEm, 2, pEm->m75a, -1);
        pEm->m738 = 0;
        pEm->m71e = 3;
        break;
    case 3:
        dmg_set(pEm, 2, pEm->m75a, -1);
        pEm->m738 = 0;
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 4:
        dmg_set(pEm, 2, pEm->m75a, -1);
        pEm->m738 = 0;
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 5:
        pEm->m71e = 3;
        Human_com_damage_set(pEm, 6, pEm->m665, pEm->m666, 10, 0);
        pEm->m738 = 0;
        break;
    case 15:
        dmg_set(pEm, 2, pEm->m75a, -1);
        pEm->m738 = 0;
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        break;
    case 16:
    case 17:
        break;
    case 18:
        Human_com_damage_set(pEm, 1, Dir_base_get2(pEm->mpWmat, pEm->mDamage_dir, pEm->mCut_result) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 19:
        Human_com_damage_set(pEm, 1, Dir_base_get2(pEm->mpWmat, pEm->mDamage_dir, pEm->mCut_result) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 20:
    case 8:
    case 9:
    case 6:
    case 7:
        break;
    case 10:
        Human_com_damage_set(pEm, 1, Dir_base_get2(pEm->mpWmat, pEm->mDamage_dir, pEm->mCut_result) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 11:
    case 12:
    case 13:
    case 32:
        break;
    case 26:
        pEm->m738 = 2;
        Human_damage_set_prepare(pEm);
        return 1;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
