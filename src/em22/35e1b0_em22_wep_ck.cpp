// Recovered from em22.cpp: em22_wep_ck at 0x35e1b0, 260 bytes.
// em22_wep_ck

#ifndef RECOVERED_EM22_WEP_CK_CPP
#define RECOVERED_EM22_WEP_CK_CPP

// em22_wep_ck at 0x35e1b0 (260 bytes, em22.cpp).

class classEMNPC_CORE;

class classWEAPON {
public:
    unsigned char _pad_0[0x397];
    signed char m397;          // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;       // +0x4e8
};

struct EM22_FREE {
    classWEAPON * pWep;        // +0x0
    unsigned char _pad_4[0x38 - 4];
    unsigned char m38;         // +0x38
    unsigned char m39;         // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[0x4c9 - 0x18];
    signed char mGuard_flag;   // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;  // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon;    // +0x51c
    int m520;                  // +0x520
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;           // +0x9a0
};

extern "C" classWEAPON * em_useful_weapon_search(classEMNPC_CORE *, float, int);

unsigned char em22_wep_ck(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;
    classWEAPON * pWep;

    pFree = &pEm->mFree;
    if (pEm->mEmnpc_rno1 && !pEm->mpWeapon) {
        pWep = em_useful_weapon_search((classEMNPC_CORE *)pEm, pEm->m520 ? 500.0f : 2000.0f, 17);
        if (pWep && (pWep->mAttr & 3) == 1 && !pWep->m397) {
            pFree->pWep = pWep;
            pEm->mRno2 = 37;
            pEm->mRno3 = 0;
            pEm->mEmnpc_rno1 = 0;
            pEm->mGuard_flag = 0;
            *((unsigned char *)pEm + 0x9cc) = 0;
            *((unsigned char *)pEm + 0x9d5) = 0;
            pFree = &pEm->mFree;
            if (pEm->mMuteki_flag < 0)
                pEm->mMuteki_flag = 1;
            if (pFree->m38)
                pFree->m38--;
            if (pFree->m39)
                pFree->m39--;
            return 1;
        }
    }
    return 0;
}

#endif
