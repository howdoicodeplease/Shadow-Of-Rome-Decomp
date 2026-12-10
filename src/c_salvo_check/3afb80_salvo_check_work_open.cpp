// Recovered from c_salvo_check.cpp: salvo_check_work_open at 0x3afb80, 704 bytes.
// list append as an inline with its own pPrev/pNext; mask test as ((x)!=0)!=0

// classSALVO_CHECK::salvo_check_work_open at 0x3afb80, 704 bytes.

#ifndef RECOVERED_SALVO_CHECK_WORK_OPEN_CPP
#define RECOVERED_SALVO_CHECK_WORK_OPEN_CPP

#include "include/vu0.h"

class classCHARACTER;

struct SALVO_ACT_INFO_TBL {
    unsigned char _pad_0[8];
    signed char type;               // +0x08
    unsigned char group;            // +0x09
    unsigned char _pad_a[2];
};

struct SALVO_CHECK_WORK {
    signed char be_flag;            // +0x00
    unsigned char id;               // +0x01
    unsigned char _pad_2[6];
    classCHARACTER * pTg;           // +0x08
    unsigned char group;            // +0x0c
    unsigned char _pad_d[0x20 - 0xd];
    SALVO_CHECK_WORK * pPrev;       // +0x20
    SALVO_CHECK_WORK * pNext;       // +0x24
    unsigned char _pad_28[0x30 - 0x28];
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x10];
    SALVO_CHECK_WORK mWork[16];     // +0x10
    SALVO_CHECK_WORK * mpHead[256]; // +0x310
    unsigned char _pad_710[0xa30 - 0x710];
    unsigned int mResearch_mask_flag[8];   // +0xa30
    void work_link(SALVO_CHECK_WORK * pWork) {
        SALVO_CHECK_WORK * pPrev;
        SALVO_CHECK_WORK * pNext;
        pPrev = mpHead[pWork->group];
        if (!pPrev) {
            mpHead[pWork->group] = pWork;
        } else {
            for (pNext = pPrev->pNext; pNext; pNext = pNext->pNext) {
                pPrev = pNext;
            }
            pPrev->pNext = pWork;
            pWork->pPrev = pPrev;
        }
    }
    SALVO_CHECK_WORK * salvo_check_work_open(int id, classCHARACTER * pTg);
};

extern SALVO_ACT_INFO_TBL DAT_00495890[];
extern SALVO_ACT_INFO_TBL DAT_00483460[];
extern unsigned char DAT_00551410;
extern "C" void * memset(void *, int, unsigned int);

SALVO_CHECK_WORK * classSALVO_CHECK::salvo_check_work_open(int id, classCHARACTER * pTg)
{
    SALVO_ACT_INFO_TBL * pInfo_tbl;
    SALVO_CHECK_WORK * pWork;
    int i;
    SALVO_CHECK_WORK * pPrev;
    SALVO_CHECK_WORK * pNext;

    if (id >= 256) {
        return 0;
    }
    if (((mResearch_mask_flag[id >> 5] & (1 << (id & 0x1f))) != 0) != 0) {
        return 0;
    }
    if (DAT_00551410) {
        pInfo_tbl = &DAT_00495890[id];
    } else {
        pInfo_tbl = &DAT_00483460[id];
    }
    switch (pInfo_tbl->type) {
    case 0:
        break;
    case 1:
        pWork = mWork;
        for (i = 0; i < 16; i++, pWork++) {
            if (pWork->be_flag && pWork->id == id) {
                return 0;
            }
        }
        break;
    case 2:
        pWork = mWork;
        for (i = 0; i < 16; i++, pWork++) {
            if (pWork->be_flag && pWork->id == id) {
                pPrev = pWork->pPrev;
                pNext = pWork->pNext;
                memset(pWork, 0, sizeof(SALVO_CHECK_WORK));
                pWork->be_flag = 1;
                pWork->id = id;
                pWork->group = pInfo_tbl->group;
                pWork->pPrev = pPrev;
                pWork->pNext = pNext;
                return pWork;
            }
        }
        break;
    case 3:
        pWork = mWork;
        for (i = 0; i < 16; i++, pWork++) {
            if (pWork->be_flag && pWork->id == id && pWork->pTg == pTg) {
                return 0;
            }
        }
        break;
    }
    pWork = mWork;
    for (i = 0; i < 16; i++, pWork++) {
        if (!pWork->be_flag) {
            memset(pWork, 0, sizeof(SALVO_CHECK_WORK));
            pWork->be_flag = 1;
            pWork->id = id;
            pWork->group = pInfo_tbl->group;
            pWork->pPrev = 0;
            pWork->pNext = 0;
            work_link(pWork);
            return pWork;
        }
    }
    return 0;
}

#endif
