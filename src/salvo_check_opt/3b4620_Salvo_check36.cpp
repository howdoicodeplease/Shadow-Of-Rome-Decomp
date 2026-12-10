// Recovered from salvo_check_opt.cpp: Salvo_check36 at 0x3b4620, 584 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK36_CPP
#define RECOVERED_SALVO_CHECK36_CPP

// Salvo_check36 at 0x3b4620, 584 bytes (salvo_check_opt.cpp).
// Step 0 starts a 180-frame window for 7 hits. Step 1 ends (3) when the
// enemy is gone or the window runs out; each hit by the player with weapon 11
// or 13 counts down and restarts the window, and the 7th opens salvo 7
// (and salvo 154 in a replay).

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
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    unsigned char _pad_3;
    short mTimer;                  // +0x4
    short mFlag;                   // +0x6
    classEMNPC_CORE *mpEm;         // +0x8
};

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

static inline void salvo_open_em(int no, classEMNPC_CORE *pEm)
{
    SALVO_CHECK_WORK *pNew = DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)pEm);
    if (pNew != 0 && pEm != 0) {
        pNew->mpEm = pEm;
    }
}

int Salvo_check36(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    void *pPl = DAT_004e6e60;
    classEMNPC_CORE *pEm = pWork->mpEm;
    SALVO_CHECK_WORK *pNew;

    switch (pWork->mStep) {
    case 0:
        pWork->mTimer = 180;
        pWork->mFlag = 7;
        pWork->mStep++;
        break;
    case 1:
        if (timer_check(pWork)) {
            DAT_00560734 &= ~0x400000;
            return 3;
        }
        if (--pWork->mTimer < 0) {
            DAT_00560734 &= ~0x400000;
            return 3;
        }
        if (pEm->m30 & 0x2000000001UL) {
            WEAPON_WORK *pWep = pWork->mpEm->mpWeapon;
            if (pWep != 0 && pWep->mType == 4 && pWep->mpOwner == pPl) {
                switch (pWep->mId) {
                case 11:
                case 13:
                    if (--pWork->mFlag == 0) {
                        {
                            SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(7, 0);
                            WSET(w, PNULL)
                        }
                        if (DAT_00551410 != 0 && (pEm->m30 & 0x2000000000UL) == 0) {
                            SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(154, (classCHARACTER *)pEm);
                            WSET(w, pEm)
                        }
                        return 1;
                    }
                    pWork->mTimer = 180;
                    break;
                }
            }
        }
        break;
    }
    return 0;
}

#endif
