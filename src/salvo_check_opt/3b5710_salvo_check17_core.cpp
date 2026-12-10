// Recovered from salvo_check_opt.cpp: salvo_check17_core at 0x3b5710, 396 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK17_CORE_CPP
#define RECOVERED_SALVO_CHECK17_CORE_CPP

// salvo_check17_core  0x3b5710  (396 bytes)  from salvo_check_opt.cpp
// Salvo check 17: fails (-1) when the enemy is gone or dead, times out (3)
// when the check timer runs down; otherwise, once the player hits the
// enemy, rates the hit by the enemy's held weapon kind and the work's
// counter bits (1 = success, 3 = failed).

class classWEAPON {
public:
    unsigned char _pad_0;
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[0x4e8 - 0x2];
    unsigned long mAttr;            // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x20 - 0x1];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x474 - 0x38];
    classWEAPON *mpWep;             // +0x474
};

struct SALVO_CHECK_WORK {
    int m0;                         // +0x0
    short mTimer;                   // +0x4
    short mCnt;                     // +0x6
    classEMNPC_CORE *mpEm;          // +0x8
};

int Pr_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long attr, int mode);

static inline int em_lost(classEMNPC_CORE *pEm)
{
    if (pEm == 0) {
        return 1;
    }
    if (pEm->mFlag & 8) {
        return 1;
    }
    return 0;
}

static inline int timer_check(SALVO_CHECK_WORK *pWork)
{
    if (em_lost(pWork->mpEm)) {
        return -1;
    }
    if (--pWork->mTimer == 0) {
        return -1;
    }
    return 0;
}

int salvo_check17_core(SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm;
    classWEAPON *pWep;

    pEm = pWork->mpEm;
    if (timer_check(pWork))
        return 3;
    if (Pr_atck_by_pl_check(pEm, 1, 0)) {
        if (pEm->mCondition & 0x120000000)
            return 3;
        pWep = pEm->mpWep;
        if (pWep && pWep->mKind == 4) {
            switch (pWep->mAttr & 3) {
            case 1:
            case 3:
                return (pWork->mCnt & 0x7f) ? 3 : 1;
            case 2:
                if (!(pWep->mAttr & 0x800000000000))
                    return (pWork->mCnt & 0x7f) ? 1 : 3;
                break;
            }
        }
        return 3;
    }
    return (pEm->mCondition2 & 8) ? 3 : 0;
}

#endif
