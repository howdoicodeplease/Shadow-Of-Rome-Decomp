// Recovered from ctrl1d.cpp: ctrl1d_near_work_search at 0x38b450, 1348 bytes.

// Recovered from ctrl1d.cpp: ctrl1d_near_work_search at 0x38b450, 1348 bytes.
// Looks through the three work lists for the nearest live characters to the
// controller's point: one kind (attribute bit 43 clear) within dist0 and the
// other within dist1, each needing a clear line of sight from the
// controller. After the first list, a found near character is only replaced
// while it is still flagged in its second byte. Returns the second kind if
// one was found, else the first.

#ifndef RECOVERED_CTRL1D_NEAR_WORK_SEARCH_CPP
#define RECOVERED_CTRL1D_NEAR_WORK_SEARCH_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classADJ_SCR_MAN;

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mActive;          // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mAttr;            // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x260];
    float mHeight;                  // +0x300
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *mpNext;          // +0x0
    classOBJ_MODEL *mpWork;         // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[3];       // +0x0
};

struct CTRL1D_FREE {
    sceVu0FVECTOR mPos;             // +0x0
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x304];
    CTRL1D_FREE *mpFree;            // +0x3a4
};

extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

static inline int Ctrl1d_line_check(classCTRL *pCtrl, classOBJ_MODEL *pObj)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    Vu0CopyVectorMove(pos0, pCtrl->mPos);
    Vu0CopyVectorMove(pos1, pObj->mPos);
    pos1[1] += pObj->mHeight;
    return Adj_scr_line_check(&DAT_004c8a60, 3, pos1, pos0, 0, 0);
}

classOBJ_MODEL * ctrl1d_near_work_search(classCTRL * pCtrl, float dist0, float dist1)
{
    WORK_MAN_LIST * pList;
    CTRL1D_FREE * pCf;
    classOBJ_MODEL * pChr0;
    classOBJ_MODEL * pChr1;
    classOBJ_MODEL * pChr2;
    float dist2;

    pChr0 = 0;
    pChr1 = 0;
    pCf = pCtrl->mpFree;
    for (pList = DAT_004e69e0.mpList[0]; pList != 0; pList = pList->mpNext) {
        pChr2 = pList->mpWork;
        if (!(pChr2->mBe_flag & 4)) continue;
        if (pChr2->mCondition & 0x1000000000UL) continue;
        dist2 = sqrtf((pChr2->mPos[2] - pCf->mPos[2]) * (pChr2->mPos[2] - pCf->mPos[2]) +
                      (pChr2->mPos[0] - pCf->mPos[0]) * (pChr2->mPos[0] - pCf->mPos[0]));
        if (!(pChr2->mAttr & 0x80000000000UL)) {
            if (!(dist0 <= dist2)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist0 = dist2;
                    pChr0 = pChr2;
                }
            }
        } else {
            if (!(dist1 <= dist2)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist1 = dist2;
                    pChr1 = pChr2;
                }
            }
        }
    }
    for (pList = DAT_004e69e0.mpList[1]; pList != 0; pList = pList->mpNext) {
        pChr2 = pList->mpWork;
        if (!(pChr2->mBe_flag & 4)) continue;
        if (pChr2->mCondition & 0x1000000000UL) continue;
        dist2 = sqrtf((pChr2->mPos[2] - pCf->mPos[2]) * (pChr2->mPos[2] - pCf->mPos[2]) +
                      (pChr2->mPos[0] - pCf->mPos[0]) * (pChr2->mPos[0] - pCf->mPos[0]));
        if (!(pChr2->mAttr & 0x80000000000UL)) {
            if (!(dist0 <= dist2) && (!pChr0 || pChr0->mActive)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist0 = dist2;
                    pChr0 = pChr2;
                }
            }
        } else {
            if (!(dist1 <= dist2) && (!pChr1 || pChr1->mActive)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist1 = dist2;
                    pChr1 = pChr2;
                }
            }
        }
    }
    for (pList = DAT_004e69e0.mpList[2]; pList != 0; pList = pList->mpNext) {
        pChr2 = pList->mpWork;
        if (!(pChr2->mBe_flag & 4)) continue;
        if (pChr2->mCondition & 0x1000000000UL) continue;
        dist2 = sqrtf((pChr2->mPos[2] - pCf->mPos[2]) * (pChr2->mPos[2] - pCf->mPos[2]) +
                      (pChr2->mPos[0] - pCf->mPos[0]) * (pChr2->mPos[0] - pCf->mPos[0]));
        if (!(pChr2->mAttr & 0x80000000000UL)) {
            if (!(dist0 <= dist2) && (!pChr0 || pChr0->mActive)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist0 = dist2;
                    pChr0 = pChr2;
                }
            }
        } else {
            if (!(dist1 <= dist2) && (!pChr1 || pChr1->mActive)) {
                if (!Ctrl1d_line_check(pCtrl, pChr2)) {
                    dist1 = dist2;
                    pChr1 = pChr2;
                }
            }
        }
    }
    if (pChr1) {
        return pChr1;
    }
    return pChr0;
}

#endif
