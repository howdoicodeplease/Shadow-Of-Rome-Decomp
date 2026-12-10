// Recovered from salvo_check_opt.cpp: Salvo_check0e at 0x3b63c0, 504 bytes.
// inline_miner clean C

#ifndef RECOVERED_SALVO_CHECK0E_CPP
#define RECOVERED_SALVO_CHECK0E_CPP

// Salvo_check0e at 0x3b63c0 (salvo_check_opt.cpp).
// Step 0 starts a 300-frame window. Step 1 ends (3) when the enemy is gone,
// the window runs out or the enemy has condition2 bit 3. A player attack or
// throw (or a weapon-bit-37 attack while the enemy's live status is 16)
// opens salvo 7 and ends the check (1), unless the enemy has condition bits
// 29/32 or is in common damage 19..22 (3).

class classCHARACTER;

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;        // +0x0
    unsigned char _pad_1[0x20 - 1];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long mCondition2;     // +0x30
    unsigned char _pad_38[0x664 - 0x38];
    signed char mCom_damage_id;    // +0x664
    unsigned char _pad_665[0x74f - 0x665];
    signed char mLive_status;      // +0x74f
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

int Pr_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long attr, int flag);
int Pr_throw_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long attr, int flag);

static inline int em_lost(classEMNPC_CORE *pEm)
{
    if (pEm == 0) {
        return 1;
    }
    if (pEm->mBe_flag & 8) {
        return 1;
    }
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

int Salvo_check0e(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm = pWork->mpEm;
    SALVO_CHECK_WORK *w;

    switch (pWork->mStep) {
    case 0:
        pWork->mTimer = 300;
        pWork->mStep++;
        break;
    case 1:
        if (timer_check(pWork, pEm)) {
            return 3;
        }
        if (pEm->mCondition2 & 8) {
            return 3;
        }
        if (Pr_atck_by_pl_check(pEm, 1, 0) || Pr_throw_atck_by_pl_check(pEm, 1, 0) ||
            ((Pr_atck_by_pl_check(pEm, 0x2000000000UL, -1) ||
              Pr_throw_atck_by_pl_check(pEm, 0x2000000000UL, -1)) && pEm->mLive_status == 16)) {
            if (pEm->mCondition & 0x120000000UL) {
                return 3;
            }
            switch (pEm->mCom_damage_id) {
            case 19:
            case 20:
            case 21:
            case 22:
                return 3;
            }
            w = DAT_0055fd00.salvo_check_work_open(7, 0);
            WSET(w, PNULL)
            return 1;
        }
        break;
    }
    return 0;
}

#endif
