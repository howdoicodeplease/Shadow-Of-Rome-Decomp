// Recovered from c_audience.cpp: control at 0x1fbd80, 884 bytes.
// control

#ifndef RECOVERED_CONTROL_CPP
#define RECOVERED_CONTROL_CPP

#include "include/vu0.h"

class classWORK_MAN;

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    struct classEMNPC_CORE *pChar;
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;     // +0x20
    unsigned long mCondition_old; // +0x28
    unsigned long mCondition2;    // +0x30
    unsigned long mCondition2_old; // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];
};

struct classEMNPC_CORE {
    unsigned char mAlive;
    unsigned char _pad_1[0xc - 1];
    unsigned char m0c;
    unsigned char _pad_d[0x20 - 0xd];
    unsigned long mCondition;
    unsigned long mCondition_old;
    unsigned long mCondition2;
    unsigned long mCondition2_old;
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];
};

class classAUDIENCE {
public:
    int control(void);
};

struct WORK_MAN_HEAD {
    WORK_MAN_LIST *mpList[16];
};

extern WORK_MAN_HEAD DAT_004e69e0;
extern unsigned int DAT_004ea19c;
extern int em_ck_combo_timer __attribute__((section(".sdata")));
extern int em_ck_combo __attribute__((section(".sdata")));
extern char DAT_0049ea70[];
extern char DAT_0049ea80[];
extern char DAT_0049ea90[];
extern char DAT_0049eab0[];
extern char DAT_0049eac8[];
extern char DAT_0049eae0[];

extern "C" classPLAYER * get_pl_work_adr(WORK_MAN_HEAD *, int, void *);
extern "C" void cheer_cnt_add(classAUDIENCE *, int, int, int, unsigned char);

#define TRG(cur, old, m) (((cur) & (m)) & ~((old) & (m)))

int classAUDIENCE::control(void)
{
    WORK_MAN_LIST * pList;
    classPLAYER * pPl;
    classEMNPC_CORE * pEm;
    int em_ck_count;
    unsigned char em_ck_flag;
    char * pEm_str;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (TRG(pPl->mCondition, pPl->mCondition_old, 0x1000000000UL)) {
        cheer_cnt_add(this, -1, 0, 1, 64);
    } else if (TRG(pPl->mCondition2, pPl->mCondition2_old, 8)) {
        cheer_cnt_add(this, -1, 0, 0, 64);
    }
    if (!(DAT_004ea19c & 0x80000000)) {
        return 0;
    }
    em_ck_count = 0;
    em_ck_flag = 0;
    pEm_str = 0;
    if (--em_ck_combo_timer < 0) {
        em_ck_combo_timer = 0;
        em_ck_combo = 0;
    }
    for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
        pEm = pList->pChar;
        if (!pEm->mAlive) continue;
        if (pEm->mCondition2 & 0x1000000000UL) continue;
        if ((pPl->mPos[0] - pEm->mPos[0]) * (pPl->mPos[0] - pEm->mPos[0]) +
            (pPl->mPos[2] - pEm->mPos[2]) * (pPl->mPos[2] - pEm->mPos[2]) <= 32400.0f) {
            if (TRG(pEm->mCondition2, pEm->mCondition2_old, 0x400000014UL) ||
                TRG(pEm->mCondition2, pEm->mCondition2_old, 0x20000000000UL)) {
                em_ck_combo++;
                em_ck_combo_timer = 280;
                em_ck_count = 40;
                em_ck_flag = 7;
                pEm_str = DAT_0049ea70;
            } else if (TRG(pEm->mCondition2, pEm->mCondition2_old, 0x42)) {
                em_ck_combo++;
                em_ck_combo_timer = 190;
                em_ck_count = 30;
                em_ck_flag = 7;
                pEm_str = DAT_0049ea80;
            } else if (TRG(pEm->mCondition2, pEm->mCondition2_old, 1)) {
                em_ck_count = 20;
                em_ck_combo++;
                em_ck_combo_timer = 160;
                em_ck_flag = 0;
                pEm_str = DAT_0049ea90;
            } else if (TRG(pEm->mCondition, pEm->mCondition_old, 0x1000000000000000UL)) {
                em_ck_flag = 16;
                em_ck_count = -20;
                pEm_str = DAT_0049eab0;
            }
        } else if (TRG(pEm->mCondition2, pEm->mCondition2_old, 0x400000000UL)) {
            em_ck_count = 10;
            em_ck_flag = 1;
            pEm_str = DAT_0049eac8;
        }
        if (em_ck_count && !pEm->m0c) {
            em_ck_count = 200;
            em_ck_flag = 70;
            pEm_str = DAT_0049eae0;
        }
        if (em_ck_count && em_ck_count >= 0 && pEm_str) {
            cheer_cnt_add(this, -1, em_ck_count, em_ck_combo, em_ck_flag);
        }
    }
    return 0;
}

#endif
