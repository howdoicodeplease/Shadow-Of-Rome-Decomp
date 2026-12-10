// Recovered from c_lockon_man.cpp: target_search_enable_check at 0x1754b0, 220 bytes.
// small thread clean C

#ifndef RECOVERED_TARGET_SEARCH_ENABLE_CHECK_CPP
#define RECOVERED_TARGET_SEARCH_ENABLE_CHECK_CPP

// target_search_enable_check  0x1754b0  (220 bytes)  from c_lockon_man.cpp
// Whether the queued lock-on target may be searched by pObj's group.

class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char mFlag; // +0x0
    unsigned char _pad_1[0x382 - 1];
    short m382; // +0x382
    unsigned char _pad_384[0x450 - 0x384];
    unsigned char mGroup; // +0x450
};

struct LOCKON_WORK {
    unsigned char m0;
    unsigned char m1;
    unsigned char mFlag; // +0x2
    unsigned char m3;
    classCHARACTER *pChar; // +0x4
};

struct LOCKON_WORK_QUE {
    int mUse; // +0x0
    LOCKON_WORK *pLockon_work; // +0x4
};

int Pl_stealth_check(classCHARACTER *);

int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue)
{
    LOCKON_WORK *pLock;
    classCHARACTER *pOther;

    if (!pQue->mUse)
        return 0;
    if (!(pLock = pQue->pLockon_work))
        return 0;
    if (!(pLock->mFlag & 2))
        return 0;
    if ((pOther = pLock->pChar) == (classCHARACTER *)pObj)
        return 0;
    if (pOther->mFlag & 8)
        return 0;
    if (pOther->m382 < 0)
        return 0;
    if (!(group & (1 << pOther->mGroup)))
        return 0;
    return Pl_stealth_check(pOther) ? 0 : 1;
}

#endif
