// Recovered from c_work_man.cpp: free_main at 0x16ebf0, 1088 bytes.
// classWORK_MAN::free_main

#ifndef RECOVERED_FREE_MAIN_CPP
#define RECOVERED_FREE_MAIN_CPP

// Recovered from c_work_man.cpp: free_main at 0x16ebf0, 1088 bytes.
// classWORK_MAN::free_main: really frees a work. Takes it out of its kind's
// list, frees its buffers, runs the kind's own quit routine and shuts its
// parts down (model, hit, lock-on, ...), gives its id bit back and frees the
// list node.

#ifndef RECOVERED_WORK_MAN_FREE_MAIN_CPP
#define RECOVERED_WORK_MAN_FREE_MAIN_CPP

class classHEAP;
class classOBJ_MODEL;

typedef void (*WORK_QUIT)(classOBJ_MODEL *);

struct WORK_LIST {
    WORK_LIST *pNext;               // +0x0
    classOBJ_MODEL *pObj;           // +0x4
};

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;         // +0x000
    unsigned char mKind;            // +0x001
    unsigned char _pad_2[0xa];
    int mUnq_id;                    // +0x00c
    unsigned char _pad_10[0x22c - 0x10];
    void *mpBuf0;                   // +0x22c
    unsigned char _pad_230[4];
    void *mpBuf1;                   // +0x234
    unsigned char _pad_238[0x280 - 0x238];
    unsigned char mAdj[0x384 - 0x280];   // +0x280
    unsigned char mHit_c[0x3a0 - 0x384]; // +0x384
    WORK_QUIT mpQuit_c;             // +0x3a0
    unsigned char _pad_3a4[0x3b0 - 0x3a4];
    void *mpBuf4_0;                 // +0x3b0  (the model part for the other kinds)
    void *mpBuf4_1;                 // +0x3b4
    unsigned char _pad_3b8[0x430 - 0x3b8];
    unsigned char mHit[0x43c - 0x430];   // +0x430
    unsigned char mLockon[0x4b0 - 0x43c]; // +0x43c
    unsigned char mHit_4[0x50c - 0x4b0]; // +0x4b0
    WORK_QUIT mpQuit_4;             // +0x50c
    unsigned char _pad_510[0x694 - 0x510];
    WORK_QUIT mpQuit_3;             // +0x694
    void *mpBuf3_0;                 // +0x698
    void *mpBuf3_1;                 // +0x69c
    unsigned char _pad_6a0[0x6ac - 0x6a0];
    void *mpBuf8;                   // +0x6ac
    unsigned char _pad_6b0[4];
    WORK_QUIT mpQuit_1;             // +0x6b4
    unsigned char _pad_6b8[0x6e0 - 0x6b8];
    void *mpBuf1_0;                 // +0x6e0
    void *mpBuf1_1;                 // +0x6e4
    unsigned char _pad_6e8[0x768 - 0x6e8];
    WORK_QUIT mpQuit_8;             // +0x768
    unsigned char _pad_76c[0x7bc - 0x76c];
    WORK_QUIT mpQuit_0;             // +0x7bc
    void *mpBuf0_0;                 // +0x7c0
    void *mpBuf0_1;                 // +0x7c4
    unsigned char _pad_7c8[0x870 - 0x7c8];
    unsigned char mThink[4];        // +0x870
};

extern int DAT_004bd6c0;
extern int DAT_00558540;

extern "C" void free(classHEAP *, void *);
extern "C" void FUN_00171c90(void *);
extern "C" void FUN_001584d0(void *);
extern "C" void FUN_00173280(void *);
extern "C" void FUN_001736b0(void *);
extern "C" void remove(void *, void *);

struct WORK_MAN_LIST_FLG {
    unsigned int mList_busy_flag[8];
    unsigned int mList_busy_old_flag[8];
};

class classWORK_MAN {
public:
    WORK_LIST *mpTop[16];           // +0x00
    WORK_LIST *mpEnd[16];           // +0x40
    WORK_MAN_LIST_FLG mList_flag[16]; // +0x80

    void free_main(classOBJ_MODEL *pObj);

    void unq_free(int type, int *pId)
    {
        if (*pId >= 0) {
            mList_flag[type].mList_busy_flag[(*pId & 0xffff) >> 5] &= ~(1 << (*pId & 0x1f));
            *pId = -1;
        }
    }

    WORK_LIST *list_remove(classOBJ_MODEL *pObj)
    {
        WORK_LIST *p;
        WORK_LIST **ppEnd;
        WORK_LIST *pPrev;
        WORK_LIST **ppTop;

        ppTop = &mpTop[pObj->mKind];
        ppEnd = ppTop + 16;
        pPrev = 0;
        for (p = *ppTop; p; pPrev = p, p = p->pNext) {
            if (p->pObj == pObj) {
                if (!pPrev) {
                    *ppTop = p->pNext;
                } else {
                    pPrev->pNext = p->pNext;
                }
                if (p == *ppEnd) {
                    *ppEnd = pPrev;
                }
                return p;
            }
        }
        return 0;
    }
};

#define BUF_FREE(p) \
    if (p) { \
        free((classHEAP *)&DAT_004bd6c0, p); \
        p = 0; \
    }

void classWORK_MAN::free_main(classOBJ_MODEL *pObj)
{
    WORK_LIST *pList;

    pList = list_remove(pObj);
    if (!pList) {
        return;
    }
    BUF_FREE(pObj->mpBuf0);
    BUF_FREE(pObj->mpBuf1);
    switch (pObj->mKind) {
    case 0:
        if (pObj->mpQuit_0) {
            pObj->mpQuit_0(pObj);
        }
        BUF_FREE(pObj->mpBuf0_0);
        BUF_FREE(pObj->mpBuf0_1);
        FUN_00171c90(pObj->mAdj);
        FUN_001584d0(&pObj->mpBuf4_0);
        FUN_00173280(pObj->mHit);
        FUN_001736b0(pObj->mLockon);
        break;
    case 2:
        if (pObj->mpQuit_1) {
            pObj->mpQuit_1(pObj);
        }
        BUF_FREE(pObj->mpBuf1_0);
        BUF_FREE(pObj->mpBuf1_1);
        FUN_00171c90(pObj->mAdj);
        FUN_001584d0(&pObj->mpBuf4_0);
        FUN_00173280(pObj->mHit);
        FUN_001736b0(pObj->mLockon);
        remove(&DAT_00558540, pObj->mThink);
        break;
    case 1:
        if (pObj->mpQuit_1) {
            pObj->mpQuit_1(pObj);
        }
        BUF_FREE(pObj->mpBuf1_0);
        BUF_FREE(pObj->mpBuf1_1);
        FUN_00171c90(pObj->mAdj);
        FUN_001584d0(&pObj->mpBuf4_0);
        FUN_00173280(pObj->mHit);
        FUN_001736b0(pObj->mLockon);
        remove(&DAT_00558540, pObj->mThink);
        break;
    case 3:
        if (pObj->mpQuit_3) {
            pObj->mpQuit_3(pObj);
        }
        BUF_FREE(pObj->mpBuf3_0);
        BUF_FREE(pObj->mpBuf3_1);
        FUN_00171c90(pObj->mAdj);
        FUN_001584d0(&pObj->mpBuf4_0);
        FUN_00173280(pObj->mHit);
        FUN_001736b0(pObj->mLockon);
        break;
    case 4:
        if (pObj->mpQuit_4) {
            pObj->mpQuit_4(pObj);
        }
        BUF_FREE(pObj->mpBuf4_0);
        BUF_FREE(pObj->mpBuf4_1);
        FUN_00171c90(pObj->mAdj);
        FUN_00173280(pObj->mHit_4);
        break;
    case 8:
        if (pObj->mpQuit_8) {
            pObj->mpQuit_8(pObj);
        }
        BUF_FREE(pObj->mpBuf8);
        FUN_00171c90(pObj->mAdj);
        FUN_001584d0(&pObj->mpBuf4_0);
        FUN_00173280(pObj->mHit);
        break;
    case 12:
        if (pObj->mpQuit_c) {
            pObj->mpQuit_c(pObj);
        }
        FUN_00171c90(pObj->mAdj);
        FUN_00173280(pObj->mHit_c);
        break;
    }
    unq_free(pObj->mKind, &pObj->mUnq_id);
    free((classHEAP *)&DAT_004bd6c0, pList);
}

#endif

#endif
