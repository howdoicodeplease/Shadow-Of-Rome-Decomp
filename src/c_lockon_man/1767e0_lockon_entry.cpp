// Recovered from c_lockon_man.cpp: lockon_entry at 0x1767e0, 684 bytes.
// lock-on work queue entry

// Recovered from c_lockon_man.cpp: classLOCKON_MAN::lockon_entry at 0x1767e0, 684 bytes.
// Queues every active work of pLock into the bank opposite mBank (at most
// 64 entries). Each work's world position is refreshed first: from a joint
// pair of its model (the upper joint, raised a third of the way toward the
// lower one), from a plain position, or from a matrix applied to an offset
// (or the origin). The previous position is kept beside it, and the work's
// flags are copied with the cancel bits cleared. Returns the number queued.

#ifndef RECOVERED_LOCKON_ENTRY_CPP
#define RECOVERED_LOCKON_ENTRY_CPP

#include "include/vu0.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

class classOBJ_MODEL {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;          // +0x8
    unsigned char mRes_id;             // +0x9
    unsigned char _pad_a[0x90 - 0xa];
    sceVu0FVECTOR mPos;                // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    sceVu0FMATRIX *mpWmat;             // +0xe0
};

struct LOCKON_WORK {
    unsigned char mFlag;               // +0x00
    unsigned char _pad_1;
    unsigned char mAttr;               // +0x02
    unsigned char _pad_3;
    classOBJ_MODEL *mpObj;             // +0x04
    sceVu0FMATRIX *mpMat;              // +0x08
    float *mpPos;                      // +0x0c
    sceVu0FVECTOR mWpos;               // +0x10
    sceVu0FVECTOR mWpos_old;           // +0x20
    unsigned char _pad_30[4];
    unsigned char mAttr_base;          // +0x34
    unsigned char _pad_35[0x40 - 0x35];
};

struct LOCKON_WORK_QUE {
    class classLOCKON *pLock;
    LOCKON_WORK *pLock_wk;
};

class classLOCKON {
public:
    signed char mWork_num;             // +0x0
    unsigned char _pad_1[3];
    LOCKON_WORK *mpWork;               // +0x4
};

class classLOCKON_MAN {
public:
    signed char mCounts[2];            // +0x0
    signed char mBank;                 // +0x2
    unsigned char _pad_3[5];
    LOCKON_WORK_QUE mQue[2][64];       // +0x8
    int lockon_entry(classLOCKON *pLock, unsigned char cancel);
};

extern unsigned char **DAT_00432c40[];
extern sceVu0FVECTOR DAT_0042be20;

static inline unsigned char *JntTbl(classOBJ_MODEL *pObj)
{
    return DAT_00432c40[pObj->mRes_group][pObj->mRes_id];
}

int classLOCKON_MAN::lockon_entry(classLOCKON *pLock, unsigned char cancel)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock_wk;
    sceVu0FVECTOR zvec;
    int entry_num;
    int cnt;
    int jnt_no0;
    int jnt_no1;
    int wb_no;

    *(QWORD *)zvec = *(QWORD *)DAT_0042be20;
    entry_num = 0;
    wb_no = mBank ^ 1;
    pLock_wk = pLock->mpWork;
    if (!pLock_wk) return 0;
    for (cnt = 0; cnt < pLock->mWork_num; cnt++, pLock_wk++) {
        if (mCounts[wb_no] >= 64) return entry_num;
        if (pLock_wk->mFlag) {
            pQue = &mQue[wb_no][mCounts[wb_no]];
            pQue->pLock = pLock;
            pQue->pLock_wk = pLock_wk;
            if (!pLock_wk->mpMat) {
                if (pLock_wk->mpPos) {
                    Vu0CopyVector(pLock_wk->mWpos, pLock_wk->mpPos);
                    Vu0CopyVectorMove(pLock_wk->mWpos_old, pLock_wk->mWpos);
                } else {
                    jnt_no0 = JntTbl(pLock_wk->mpObj)[11];
                    jnt_no1 = JntTbl(pLock_wk->mpObj)[10];
                    Vu0CopyVectorMove(pLock_wk->mWpos, pLock_wk->mpObj->mpWmat[jnt_no0][3]);
                    pLock_wk->mWpos[1] += (pLock_wk->mpObj->mpWmat[jnt_no1][3][1] - pLock_wk->mpObj->mpWmat[jnt_no0][3][1]) / 3.0f;
                    Vu0CopyVectorMove(pLock_wk->mWpos_old, pLock_wk->mpObj->mPos);
                }
            } else {
                if (pLock_wk->mpPos) {
                    sceVu0ApplyMatrix(pLock_wk->mWpos, *pLock_wk->mpMat, pLock_wk->mpPos);
                } else {
                    sceVu0ApplyMatrix(pLock_wk->mWpos, *pLock_wk->mpMat, zvec);
                }
                Vu0CopyVectorMove(pLock_wk->mWpos_old, pLock_wk->mWpos);
            }
            pLock_wk->mAttr = pLock_wk->mAttr_base & ~cancel;
            entry_num++;
            mCounts[wb_no]++;
        }
    }
    return entry_num;
}

#endif
