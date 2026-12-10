// Recovered from em22.cpp: em22_wep_break_ck at 0x354210, 288 bytes.
// em22_wep_break_ck

#ifndef RECOVERED_EM22_WEP_BREAK_CK_CPP
#define RECOVERED_EM22_WEP_BREAK_CK_CPP

// em22_wep_break_ck at 0x354210 (288 bytes, em22.cpp).

class classCHARACTER;
class classEMNPC_CORE;

struct EM22_FREE {
    unsigned char _pad_0[0x1a];
    unsigned char m1a;         // +0x1a
    unsigned char _pad_1b[0x23 - 0x1b];
    unsigned char m23;         // +0x23
    unsigned short m24;        // +0x24
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[224];
    void * mpBase;             // +0xe0
    unsigned char _pad_e4[0x468 - 0xe4];
    unsigned short mDamage_dir; // +0x468
    unsigned char _pad_46a[0x4c9 - 0x46a];
    signed char mGuard_flag;   // +0x4c9
    unsigned char _pad_4ca[0x71d - 0x4ca];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x9a0 - 0x71e];
    EM22_FREE mFree;           // +0x9a0
};

extern "C" unsigned char em22_cestvs_ck(classEMNPC_EX *, short);
extern "C" int Dir_base_get(void *, int);
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" void damage_start(classEMNPC_CORE *, int, int);

unsigned char em22_wep_break_ck(classEMNPC_EX * pEm, short dmg)
{
    EM22_FREE * pFree;
    unsigned char result;

    pFree = &pEm->mFree;
    result = 0;
    if (pFree->m24 & 0x1f) {
        if (pEm->mAttack_hit_flag & 1)
            result = 1;
    } else {
        if (pEm->mAttack_hit_flag & 2)
            result = 2;
    }
    if (result && em22_cestvs_ck(pEm, dmg)) {
        com_damage_init((classCHARACTER *)pEm, 15, Dir_base_get(pEm->mpBase, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        pFree->m1a = 0;
        pEm->mGuard_flag = 0;
        pFree->m23 = 0;
        switch (result) {
        case 1:
            damage_start((classEMNPC_CORE *)pEm, 7, 0);
            break;
        case 2:
            damage_start((classEMNPC_CORE *)pEm, 6, 0);
            break;
        }
        return 1;
    }
    return 0;
}

#endif
