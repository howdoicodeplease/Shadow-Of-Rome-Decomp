// Recovered from salvo_check_opt.cpp: Salvo_check06 at 0x3b7370, 428 bytes.
// Fable clean C

#ifndef RECOVERED_SALVO_CHECK06_CPP
#define RECOVERED_SALVO_CHECK06_CPP

// Salvo_check9a at 0x3b2950, 528 bytes (salvo_check_opt.cpp).
// Step 0 starts a 180-frame window. Step 1 ends (3) when the enemy is gone
// or the window runs out; a hit by the player with weapon 11 or 13 opens
// salvo 7, and salvo 154 unless the enemy has condition bit 37.

class classCHARACTER;

struct WEAPON_WORK {
    unsigned char _pad_0;
    unsigned char mType;           // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x388 - 3];
    void *mpOwner;                 // +0x388
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1[0x20 - 1];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x478 - 0x38];
    WEAPON_WORK *mpWeapon;         // +0x478
    unsigned char _pad_47c[0x664 - 0x47c];
    signed char m664;              // +0x664
    unsigned char _pad_665[0x753 - 0x665];
    signed char m753;              // +0x753
    unsigned char _pad_754[0x77d - 0x754];
    signed char m77d;              // +0x77d
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    unsigned char _pad_3;
    short mTimer;                  // +0x4
    short mFlag;                   // +0x6
    classEMNPC_CORE *mpEm;         // +0x8
    unsigned char _pad_c;
    unsigned char m0d;             // +0xd
};
class classSAVEDATA {
public:
    void gain_career(int no, int num);
};
extern classSAVEDATA DAT_00551c00;
#define SOPEN(no) { SALVO_CHECK_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, 0); WSET(w_, PNULL) }

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

#define PNULL ((classEMNPC_CORE *)0)
#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }
extern classSALVO_CHECK DAT_0055fd00;
extern void *DAT_004e6e60;
extern unsigned char DAT_00551410;
extern unsigned int DAT_00560734;


static inline int em_lost(classEMNPC_CORE *pEm)
{
    if (pEm == 0) {
        return 1;
    }
    if (pEm->mFlag & 8) {
        return 1;
    }
end:
    return 0;
}

static inline int timer_check(SALVO_CHECK_WORK *pWork, classEMNPC_CORE *pEm)
{
    if (em_lost(pEm)) {
        return -1;
    }
    if (--pWork->mTimer == 0) {
        return -1;
    }
    return 0;
}


extern unsigned int DAT_00560730;
int Pr_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long attr, int mode);

static inline int check05_core(SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm = pWork->mpEm;
    SALVO_CHECK_WORK *w;

    if (timer_check(pWork, pEm)) {
        return 3;
    }
    if (Pr_atck_by_pl_check(pEm, 1, -1)) {
        if (pEm->m77d != 0) {
        pEm = pWork->mpEm;
        w = DAT_0055fd00.salvo_check_work_open(6, (classCHARACTER *)pEm);
        WSET(w, pEm)
        if (w) {
            DAT_00560730 |= 0x20;
        }
        SOPEN(7)
        return 1;
        }
        return 3;
    }
    return 0;
}

int Salvo_check06(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    int ret;

    switch (pWork->mStep) {
    case 0:
        pWork->mTimer = 300;
        pWork->mStep++;
        break;
    case 1:
        ret = check05_core(pWork);
        if (ret == 3) {
            DAT_00560730 &= ~0x20;
        }
        return ret;
    }
    return 0;
}

#endif
