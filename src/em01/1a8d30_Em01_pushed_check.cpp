// Recovered from em01.cpp: Em01_pushed_check at 0x1a8d30, 256 bytes.
// Em01_pushed_check

#ifndef RECOVERED_EM01_PUSHED_CHECK_CPP
#define RECOVERED_EM01_PUSHED_CHECK_CPP

// Em01_pushed_check at 0x1a8d30 (256 bytes, em01.cpp).

class classEMNPC_CORE;

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus0;    // +0x20
    unsigned long mStatus1;    // +0x28
    unsigned char _pad_30[0x304 - 0x30];
    short mWeight;             // +0x304
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus0;    // +0x20
    unsigned long mStatus1;    // +0x28
    unsigned char _pad_30[660 - 0x30];
    unsigned short m294;       // +0x294
    unsigned short m296;       // +0x296
    signed char m298;          // +0x298
    unsigned char _pad_299[0x304 - 0x299];
    short mWeight;             // +0x304
    unsigned char _pad_306[0x7cc - 0x306];
    short mPushed_damage_timer; // +0x7cc
};

extern "C" classCHARACTER * pushed_work_get(classEMNPC_CORE *);

int Em01_pushed_check(classEMNPC_EX * pEm)
{
    classCHARACTER * pChr;
    unsigned int present;

    present = (pEm->m298 != 0);
    if (present != 0 || ((pEm->m294 | pEm->m296) & 6)) {
        if (pEm->mPushed_damage_timer < 30)
            return 2;
        if (pEm->mStatus1 & 1)
            return 1;
        if (pEm->mStatus1 & 2) {
            pChr = pushed_work_get((classEMNPC_CORE *)pEm);
            if (pChr) {
                if ((pChr->mStatus0 & 1) || (pChr->mStatus1 & 1))
                    return 0;
                if (pEm->mWeight < pChr->mWeight)
                    return 1;
                if (pEm->mWeight == pChr->mWeight && (void *)pChr < (void *)pEm)
                    return 1;
            }
        }
    }
    return 0;
}

#endif
