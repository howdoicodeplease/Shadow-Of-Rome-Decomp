// Recovered from em43.cpp: em43_battle_prepare at 0x369df0, 316 bytes.
// em43_battle_prepare

#ifndef RECOVERED_EM43_BATTLE_PREPARE_CPP
#define RECOVERED_EM43_BATTLE_PREPARE_CPP

// em43_battle_prepare at 0x369df0 (316 bytes, em43.cpp).

class classENEMY_PLOT;
struct EMPLOT_INDICATE_AREA_WORK;

class classEMNPC_CORE {
public:
    unsigned char mFlag;       // +0x0
    unsigned char _pad_1[0x18 - 1];
    unsigned char mChild_bit;  // +0x18
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    classEMNPC_CORE * pParent; // +0x10
    unsigned char _pad_14[0x3e - 0x14];
    signed char mChild_no;     // +0x3e
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[1300 - 0xa0];
    classEMNPC_EX * mpTarget;  // +0x514
    unsigned char _pad_518[0x710 - 0x518];
    unsigned int mCtrl_attr;   // +0x710
    unsigned char _pad_714[0x9a0 - 0x714];
    EM43_FREE mFree;           // +0x9a0
};

extern unsigned char DAT_00556a10[];

extern "C" EMPLOT_INDICATE_AREA_WORK * indicate_area_check(classENEMY_PLOT *, float *, int, int);

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void child_release(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree = &pEm->mFree;

    if (pFree->pParent && pFree->mChild_no > -1)
        pFree->pParent->mChild_bit &= ~(1 << pFree->mChild_no);
}

void em43_battle_prepare(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    classEMNPC_CORE * pParent;
    float dy;

    pFree = &pEm->mFree;
    if (indicate_area_check((classENEMY_PLOT *)DAT_00556a10, pEm->mPos, 2, 2))
        pEm->mCtrl_attr &= ~0x20;
    if (pEm->mpTarget) {
        dy = pEm->mpTarget->mPos[1] - pEm->mPos[1];
        if (!(FABS(dy) <= 150.0f))
            pEm->mCtrl_attr |= 8;
        else
            pEm->mCtrl_attr &= ~8;
    } else {
        pEm->mCtrl_attr |= 8;
    }
    pParent = pFree->pParent;
    if (pParent) {
        if (pParent->mFlag & 8)
            pFree->pParent = 0;
        else
            child_release(pEm);
    }
}

#endif
