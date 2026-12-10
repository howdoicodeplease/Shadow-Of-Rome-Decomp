// Recovered from em22.cpp: em22_set_guard_type at 0x354410, 348 bytes.
// em22_set_guard_type

#ifndef RECOVERED_EM22_SET_GUARD_TYPE_CPP
#define RECOVERED_EM22_SET_GUARD_TYPE_CPP

// em22_set_guard_type at 0x354410.

struct WEP_ATTACK_PARAM_INIT_TBL {
    unsigned char _pad_0[0x18];
    unsigned long mAttr;           // +0x18
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus;         // +0x20
    unsigned char _pad_28[0x634 - 0x28];
    WEP_ATTACK_PARAM_INIT_TBL * mpWep_param; // +0x634
};

struct EM22_FREE {
    unsigned char _pad_0[0x20];
    unsigned char mGuard_type;     // +0x20
    unsigned char _pad_21[0x36 - 0x21];
    unsigned char m36;             // +0x36
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1225];
    unsigned char mGuard_flag;     // +0x4c9
    unsigned char _pad_4ca[0x514 - 0x4ca];
    classCHARACTER * mpChr;        // +0x514
    unsigned char _pad_518[4];
    void * mpWeapon;               // +0x51c
    unsigned char _pad_520[0x9a0 - 0x520];
    EM22_FREE mFree;               // +0x9a0
};

void em22_set_guard_type(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;
    classCHARACTER * pChr;
    WEP_ATTACK_PARAM_INIT_TBL * pWep_param;

    pChr = pEm->mpChr;
    pFree = &pEm->mFree;
    pWep_param = 0;
    if (pChr != 0) {
        pWep_param = pChr->mpWep_param;
    }
    switch (pFree->mGuard_type) {
    case 1:
        if (pWep_param != 0 && (pWep_param->mAttr & 0x4000000) && pEm->mpWeapon != 0) {
            pFree->mGuard_type = 49;
        }
        break;
    case 49:
        if (pWep_param != 0 && !(pWep_param->mAttr & 0x4000000)) {
            pFree->mGuard_type = 1;
        }
        break;
    case 2:
        if (pWep_param != 0 && (pWep_param->mAttr & 0x4004000000UL)) {
            pFree->mGuard_type = 50;
        }
        if (pEm->mpChr->mStatus & 0x800000000UL) {
            pFree->mGuard_type = 50;
        }
        break;
    case 50:
        if (!(pChr->mStatus & 0x800000000UL) && pFree->m36 == 0 && pWep_param != 0 &&
            !(pWep_param->mAttr & 0x4004000000UL)) {
            pFree->mGuard_type = 2;
        }
        break;
    }
    pEm->mGuard_flag = pFree->mGuard_type;
}

#endif
