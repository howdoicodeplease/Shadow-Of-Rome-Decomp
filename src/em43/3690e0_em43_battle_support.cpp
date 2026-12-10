// Recovered from em43.cpp: em43_battle_support at 0x3690e0, 488 bytes.
// em43_battle_support; sdata ck table declared after pParent


#ifndef RECOVERED_EM43_BATTLE_SUPPORT_CPP
#define RECOVERED_EM43_BATTLE_SUPPORT_CPP

// em43_battle_support at 0x3690e0 (488 bytes, em43.cpp).

class classEMNPC_CORE;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    classEMNPC_CORE * pParent; // +0x10
    unsigned char _pad_14[0x36 - 0x14];
    short m36;                 // +0x36
    short m38;                 // +0x38
    unsigned char _pad_3a[0x41 - 0x3a];
    unsigned char m41;         // +0x41
    unsigned char _pad_42[3];
    unsigned char m45;         // +0x45
    unsigned char m46;         // +0x46
    unsigned char m47;         // +0x47
    unsigned char m48;         // +0x48
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;       // +0x16
    unsigned char _pad_17[0x28 - 0x17];
    unsigned long mCondition;  // +0x28
    unsigned char _pad_30[0x514 - 0x30];
    classPLAYER * mpTarget;    // +0x514
    unsigned char _pad_518[4];
    void * mpWeapon;           // +0x51c
    void * m520;               // +0x520
    unsigned char _pad_524[0x738 - 0x524];
    unsigned char mEmnpc_rno0; // +0x738
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char mEmnpc_rno2; // +0x73a
    unsigned char mEmnpc_rno3; // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM43_FREE mFree;           // +0x9a0
};

extern classPLAYER * DAT_004e6e60 __attribute__((section(".data")));
extern unsigned int DAT_004ec270 __attribute__((section(".data")));
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void em43_rno_set(classEMNPC_EX * pEm, unsigned char rno)
{
    EM43_FREE * pFree = &pEm->mFree;

    if (pFree->m46 != 1)
        pFree->m47 = rno;
    else
        pFree->m47 = pEm->mRno2;
    pFree->m46 = 1;
    pFree->m45 = 0;
    pEm->mEmnpc_rno0 = rno;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

unsigned char em43_caw_timer_ck(classEMNPC_EX *);
unsigned char em43_bow_supply_ck(classEMNPC_EX *);

typedef unsigned char (*EM43_CK_FUNC)(classEMNPC_EX *);

static inline unsigned char em43_ck_tbl_exec(EM43_CK_FUNC *tbl, unsigned char num, classEMNPC_EX *pEm, EM43_FREE *pFree)
{
    unsigned char i;
    for (i = 0; i < num; i++) {
        if (tbl[i](pEm)) {
            pFree->m41++;
            if (pFree->m41 > 1) {
                pFree->m41--;
                pFree->m41++;
            }
            return 1;
        }
    }
    return 0;
}

void em43_battle_support(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    classEMNPC_CORE * pParent;

    pFree = &pEm->mFree;
    pParent = pFree->pParent;
    EM43_CK_FUNC ck_tbl[2] = {
        em43_caw_timer_ck, em43_bow_supply_ck,
    };
    if (!em43_ck_tbl_exec(ck_tbl, 2, pEm, pFree)) {
        if (pFree->m45) {
            pEm->mpTarget = (classPLAYER *)pParent;
            if (pEm->m520) {
                em43_rno_set(pEm, 8);
            } else if (pEm->mpWeapon) {
                em43_rno_set(pEm, 7);
            } else {
                em43_rno_set(pEm, 2);
            }
        }
    } else {
        pFree->m41 = 0;
    }
}

#endif
