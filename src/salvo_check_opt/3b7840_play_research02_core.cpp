// Recovered from salvo_check_opt.cpp: play_research02_core at 0x3b7840, 456 bytes.
// group3 clean C

#ifndef RECOVERED_PLAY_RESEARCH02_CORE_CPP
#define RECOVERED_PLAY_RESEARCH02_CORE_CPP

// play_research02_core at 0x3b7840.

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
    unsigned char _pad_1[0x30 - 1];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x478 - 0x38];
    WEAPON_WORK *mpWeapon;         // +0x478
    unsigned char _pad_47c[0x77d - 0x47c];
    signed char m77d;              // +0x77d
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
extern unsigned int DAT_00560730;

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

int play_research02_core(SALVO_CHECK_WORK *pWork)
{
    void *pPl = DAT_004e6e60;
    classEMNPC_CORE *pEm = pWork->mpEm;
    classEMNPC_CORE *pTgt;
    WEAPON_WORK *pWep;

    if (timer_check(pWork)) {
        return 3;
    }
    pTgt = pWork->mpEm;
    if (pTgt->m30 & 0x2000000001UL) {
        pWep = pTgt->mpWeapon;
        if (pWep && pWep->mType == 4 && pWep->mId == 9 && pWep->mpOwner == pPl) {
            if (pEm->m77d == 0 && (pEm->m30 & 0x2000000000UL)) {
                {
                    SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(145, 0);
                    WSET(w, PNULL)
                }
                {
                    SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(7, 0);
                    WSET(w, PNULL)
                }
                return 3;
            }
            {
                SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(3, (classCHARACTER *)pTgt);
                WSET(w, pTgt)
                if (w) {
                    DAT_00560730 |= 4;
                }
            }
            {
                SALVO_CHECK_WORK *w = DAT_0055fd00.salvo_check_work_open(7, 0);
                WSET(w, PNULL)
            }
            return 1;
        }
        return 3;
    }
    return 0;
}

#endif
