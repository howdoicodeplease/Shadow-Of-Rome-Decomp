// Recovered from em22.cpp: em22_guard_ck_sub at 0x35e520, 288 bytes.
// em22_guard_ck_sub

#ifndef RECOVERED_EM22_GUARD_CK_SUB_CPP
#define RECOVERED_EM22_GUARD_CK_SUB_CPP

// em22_guard_ck_sub at 0x35e520 (288 bytes, em22.cpp).

class classCHARACTER {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition;  // +0x28
};

struct EM22_FREE {
    unsigned char _pad_0[0x16];
    signed char m16;           // +0x16
    unsigned char _pad_17[0x1e - 0x17];
    unsigned char m1e;         // +0x1e
    unsigned char _pad_1f[0x2e - 0x1f];
    unsigned char m2e;         // +0x2e
    unsigned char _pad_2f[0x3a - 0x2f];
    unsigned char m3a;         // +0x3a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1300];
    classCHARACTER * mpTarget; // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;           // +0x9a0
};

unsigned char em22_guard_ck_sub(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;

    pFree = &pEm->mFree;
    if (!(pEm->mpTarget->mCondition & 0xc00000000UL)) {
        if (pFree->m3a < 255)
            pFree->m3a++;
    }
    if (pFree->m16)
        pFree->m16--;
    if (!pEm->mpTarget)
        return 1;
    if (pFree->m1e)
        return 1;
    if (pEm->mpTarget->mCondition & 0x2000000)
        return 1;
    if (pEm->mpTarget->mCondition & 0x80000000UL) {
        pFree->m16 = 40;
        pFree->m3a = 0;
    }
    if (pEm->mpTarget->mCondition & 0x400000000UL) {
        if (pFree->m2e < 255)
            pFree->m2e++;
    } else if (!(pEm->mpTarget->mCondition & 0x40000000)) {
        pFree->m2e = 0;
    }
    return 0;
}

#endif
