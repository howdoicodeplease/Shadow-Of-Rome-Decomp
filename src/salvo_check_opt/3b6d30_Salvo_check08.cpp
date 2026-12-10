// Recovered from salvo_check_opt.cpp: Salvo_check08 at 0x3b6d30, 572 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK08_CPP
#define RECOVERED_SALVO_CHECK08_CPP

// Salvo_check08 at 0x3b6d30, 572 bytes (salvo_check_opt.cpp).
// Step 0 starts a 90-frame timer. Step 1 ends (3) when the enemy is gone or
// the timer runs out; once the player hits the enemy it checks the weapon the
// enemy holds and opens salvo 7 (and salvo 84 for flag 0x80) for the listed
// weapon types.

class classCHARACTER;

struct WEAPON_WORK {
    unsigned char _pad_0;
    unsigned char mType;           // +0x1
    unsigned char _pad_2[0x4e8 - 2];
    unsigned long m4e8;            // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1[0x20 - 1];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x47c - 0x38];
    WEAPON_WORK *mpWeapon;         // +0x47c
    unsigned char _pad_480[0x664 - 0x480];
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

extern classSALVO_CHECK DAT_0055fd00;

int Pr_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long flag, int mode);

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

int Salvo_check08(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm = pWork->mpEm;
    SALVO_CHECK_WORK *pNew;

    switch (pWork->mStep) {
    case 0:
        pWork->mTimer = 90;
        pWork->mStep++;
        break;
    case 1:
        if (timer_check(pWork)) {
            return 3;
        }
        if (pEm->m30 & 8) {
            return 3;
        }
        if (Pr_atck_by_pl_check(pEm, 1, 0) == 0) {
            break;
        }
        if (pEm->mCondition & 0x120000000UL) {
            return 3;
        }
        if (pEm->m753 == 13 && pEm->m664 != 23) {
            return 3;
        }
        if (pEm->mpWeapon != 0 && pEm->mpWeapon->mType == 4) {
            switch (pEm->mpWeapon->m4e8 & 3) {
            case 1:
                if ((pWork->mFlag & 0x7f) != 0) {
                    DAT_0055fd00.salvo_check_work_open(7, 0);
                    if (pWork->mFlag & 0x80) {
                        pNew = DAT_0055fd00.salvo_check_work_open(84, (classCHARACTER *)pEm);
                        if (pNew != 0 && pEm != 0) {
                            pNew->mpEm = pEm;
                        }
                    }
                    return 1;
                }
                break;
            case 2:
                if ((pWork->mFlag & 0x7f) == 0) {
                    DAT_0055fd00.salvo_check_work_open(7, 0);
                    return 1;
                }
                break;
            }
        }
        return 3;
    }
    return 0;
}

#endif
