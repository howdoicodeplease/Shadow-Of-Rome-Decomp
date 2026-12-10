// Recovered from c_work_man.cpp: malloc at 0x16f040, 1368 bytes.
// classWORK_MAN::malloc: inline table search as while(1) with break then return 0, empty cases in second switch

// Recovered from c_work.cpp: malloc at 0x16f040, 1368 bytes.
// classWORK_MAN::malloc: size an object work from the resource tables, allocate, init and link it

#ifndef RECOVERED_MALLOC_CPP
#define RECOVERED_MALLOC_CPP

class classHEAP;
class classMDR_MAN;
class classCHAIN;
class CHAIN_HEAD;

class WORK_RES_TBL {
public:
    unsigned char mGroup;
    unsigned char mId;
    unsigned char _pad_2[10];
    int mWork_size;      // +0xc
    int mExt_size;       // +0x10
};

class WORK_RES_TBL2 {
public:
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char _pad_3[5];
    int mWork_size;      // +0x8
    int mExt_size;       // +0xc
};

class MDR_MAN_INFO {
public:
    unsigned char _pad_0[12];
    CHAIN_HEAD *pChain;  // +0xc
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[12];
    int mNo;                 // +0xc
    unsigned char _pad_10[0x22c - 0x10];
    classCHAIN *mpChain;     // +0x22c
    unsigned char _pad_230[0x382 - 0x230];
    short m382;              // +0x382
    unsigned char _pad_384[0x3a4 - 0x384];
    unsigned char *m3a4;     // +0x3a4
    unsigned char _pad_3a8[0x530 - 0x3a8];
    unsigned char *m530;     // +0x530
    unsigned char _pad_534[0x76c - 0x534];
    unsigned char *m76c;     // +0x76c
};

class WORK_LIST {
public:
    WORK_LIST *pNext;
    classOBJ_MODEL *pObj;
    unsigned int _pad[2];
};

class classWORK_MAN {
public:
    WORK_LIST *mTop[16];         // +0x0
    WORK_LIST *mEnd[16];         // +0x40
    unsigned char _pad_80[0x480 - 0x80];
    classOBJ_MODEL *mPl[1];      // +0x480
    classOBJ_MODEL *malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
    void malloc_work_init(classOBJ_MODEL *, int, int, unsigned int, int);
};

extern WORK_RES_TBL DAT_004293a0[];
extern WORK_RES_TBL DAT_00429510[];
extern WORK_RES_TBL DAT_00429a90[];
extern WORK_RES_TBL DAT_00429ba0[];
extern WORK_RES_TBL DAT_0042acf0[];
extern WORK_RES_TBL2 DAT_0042b8c0[];
extern classHEAP DAT_004bd6c0;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));

extern "C" {
unsigned int *FUN_0012c6c0(classHEAP *, unsigned int, int);
void *FUN_00125d58(void *, int, unsigned int);
MDR_MAN_INFO *search(classMDR_MAN *, unsigned char, unsigned char, short);
unsigned int get_work_size(CHAIN_HEAD *);
void init(classCHAIN *, CHAIN_HEAD *);
}

inline WORK_RES_TBL *work_res_search(WORK_RES_TBL *pTbl, unsigned char group, unsigned char id)
{
    while (1) {
        if (pTbl->mGroup == 255) {
            break;
        }
        if (group == pTbl->mGroup && id == pTbl->mId) {
            return pTbl;
        }
        pTbl++;
    }
    return 0;
}

inline WORK_RES_TBL2 *work_res_search2(WORK_RES_TBL2 *pTbl, unsigned char group, unsigned char id,
                                       unsigned char type)
{
    while (1) {
        if (pTbl->mGroup == 255) {
            break;
        }
        if (group == pTbl->mGroup && id == pTbl->mId && type == pTbl->mType) {
            return pTbl;
        }
        pTbl++;
    }
    return 0;
}

classOBJ_MODEL *classWORK_MAN::malloc(unsigned int group, unsigned int id, unsigned int type,
                                      unsigned int kind)
{
    int work_size;
    unsigned char *pWork;
    WORK_RES_TBL *pRes;
    WORK_RES_TBL2 *pRes2;
    classOBJ_MODEL *pObj;
    MDR_MAN_INFO *pInfo;
    unsigned int wksize;

    pRes = 0;
    pRes2 = 0;
    switch (group) {
    case 0:
        pRes = work_res_search(DAT_004293a0, group, id);
        if (pRes != 0) {
            work_size = pRes->mWork_size;
        } else {
            work_size = 0;
        }
        break;
    case 2:
        pRes = work_res_search(DAT_00429510, group, id);
        if (pRes != 0) {
            work_size = pRes->mWork_size;
        } else {
            work_size = 0;
        }
        break;
    case 1:
        pRes = work_res_search(DAT_00429a90, group, id);
        if (pRes != 0) {
            work_size = pRes->mWork_size;
        } else {
            work_size = 0;
        }
        break;
    case 3:
        work_size = 1888;
        break;
    case 4:
        pRes = work_res_search(DAT_00429ba0, group, id);
        if (pRes != 0) {
            work_size = pRes->mWork_size + pRes->mExt_size;
        } else {
            work_size = 0;
        }
        break;
    case 8:
        pRes = work_res_search(DAT_0042acf0, group, id);
        if (pRes != 0) {
            work_size = pRes->mWork_size + pRes->mExt_size;
        } else {
            work_size = 0;
        }
        break;
    case 12:
        pRes2 = work_res_search2(DAT_0042b8c0, group, id, type);
        if (pRes2 != 0) {
            work_size = pRes2->mWork_size + pRes2->mExt_size;
        } else {
            work_size = 0;
        }
        break;
    default:
        return 0;
    }
    wksize = work_size + 48;
    pWork = (unsigned char *)FUN_0012c6c0(&DAT_004bd6c0, wksize, 16);
    if (pWork == 0) {
        return 0;
    }
    FUN_00125d58(pWork, 0, wksize);
    pObj = (classOBJ_MODEL *)(pWork + 16);
    malloc_work_init(pObj, group, id, type, kind);
    switch (group) {
    case 0:
        break;
    case 2:
        break;
    case 1:
        break;
    case 3:
        break;
    case 4:
        if (pRes != 0 && pRes->mExt_size != 0) {
            pObj->m530 = (unsigned char *)pObj + pRes->mWork_size;
        }
        break;
    case 8:
        if (pRes != 0 && pRes->mExt_size != 0) {
            pObj->m76c = (unsigned char *)pObj + pRes->mWork_size;
        }
        break;
    case 12:
        if (pRes2 != 0 && pRes2->mExt_size != 0) {
            pObj->m3a4 = (unsigned char *)pObj + pRes2->mWork_size;
        }
        break;
    }
    pInfo = search(&DAT_004b1bf8, group, id, type);
    if (pInfo != 0 && pInfo->pChain != 0) {
        pObj->mpChain = (classCHAIN *)FUN_0012c6c0(&DAT_004bd6c0, get_work_size(pInfo->pChain), 16);
        if (pObj->mpChain != 0) {
            init(pObj->mpChain, pInfo->pChain);
        }
    }
    if (mEnd[group] == 0) {
        mTop[group] = (WORK_LIST *)pWork;
    } else {
        mEnd[group]->pNext = (WORK_LIST *)pWork;
    }
    ((WORK_LIST *)pWork)->pNext = 0;
    ((WORK_LIST *)pWork)->pObj = pObj;
    mEnd[group] = (WORK_LIST *)pWork;
    if (group == 0) {
        mPl[pObj->mNo] = pObj;
    }
    if (group == 4) {
        pObj->m382 = -1;
    }
    return pObj;
}

#endif
