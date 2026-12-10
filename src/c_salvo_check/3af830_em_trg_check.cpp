// Recovered from c_salvo_check.cpp: em_trg_check at 0x3af830, 432 bytes.
// group2: classSALVO_CHECK::em_trg_check (two lock-check inlines: 2nd returns the pointer)

// em_trg_check at 0x3af830, 432 bytes.

#ifndef RECOVERED_EM_TRG_CHECK_CPP
#define RECOVERED_EM_TRG_CHECK_CPP

class classPLAYER;

class classEMNPC_CORE {
public:
    unsigned char mAttr0;               // +0x00
    unsigned char _pad_1[0x30 - 1];
    unsigned long mAttr;                // +0x30
    unsigned char _pad_38[0x450 - 0x38];
    unsigned char mChar_group;          // +0x450
    unsigned char _pad_451[0x47c - 0x451];
    void *mpLock[2];                    // +0x47c
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;              // +0x0
    classEMNPC_CORE *mpWork;            // +0x4
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[5];
    signed char mPl_damage_flag;        // +0x5
    signed char mPl_kill_flag;          // +0x6
    unsigned char _pad_7[0x71f - 7];
    signed char mFirst_atck_flag;       // +0x71f
    unsigned char _pad_720[0xa50 - 0x720];
    classEMNPC_CORE *mpTrg_em;          // +0xa50
    void em_trg_check(void);
};

extern classPLAYER *DAT_004e6e60;
extern WORK_MAN_LIST *DAT_004e69e8;
extern int (*pEm_trg_check_func_tbl[])(classSALVO_CHECK *, classPLAYER *, classEMNPC_CORE *);

inline int lock_check(classEMNPC_CORE *pEm, int no)
{
    if ((pEm->mAttr & 0x6000000001UL) && pEm->mChar_group < 4 && pEm->mpLock[no])
        return 1;
    return 0;
}

inline int lock_check2(classEMNPC_CORE *pEm, int no)
{
    if ((pEm->mAttr & 0x6000000001UL) && pEm->mChar_group < 4 && pEm->mpLock[no])
        return (int)pEm->mpLock[no];
    return 0;
}

void classSALVO_CHECK::em_trg_check(void)
{
    classPLAYER *pPl;
    WORK_MAN_LIST *pList;
    classEMNPC_CORE *pEm;
    int stop;
    int i;

    pPl = DAT_004e6e60;
    mpTrg_em = 0;
    pList = DAT_004e69e8;
    while (pList) {
        pEm = pList->mpWork;
        pList = pList->mpNext;
        if (pEm->mAttr0 & 8)
            continue;
        if (lock_check(pEm, 0) || lock_check2(pEm, 1)) {
            mpTrg_em = pEm;
            if (pEm->mAttr & 0x2000000000UL)
                mPl_kill_flag = 1;
            else if (pEm->mAttr & 1)
                mPl_damage_flag = 1;
        }
        stop = 0;
        for (i = 0; pEm_trg_check_func_tbl[i]; i++) {
            stop = pEm_trg_check_func_tbl[i](this, pPl, pEm);
            if (stop)
                break;
        }
        if (pEm->mAttr & 0x40001)
            mFirst_atck_flag = 1;
        if (stop)
            break;
    }
}

#endif
