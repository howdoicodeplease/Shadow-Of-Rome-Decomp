// Recovered from c_lockon_man.cpp: lockon_check_auto at 0x175a90, 816 bytes.
// auto lock-on; layout from lockon_check_manual, pos_sv copy via Vu0CopyVectorMoveI (dead lw from stack)

// Recovered from c_lockon_man.cpp: lockon_check_auto at 0x175a90, 816 bytes.
// Automatic lock-on: among the queued targets the player may lock (same
// group mask, in range, in sight), keep the one with the best priority,
// then the nearest one within 60 degrees of the facing direction (a better
// priority target within 180 units wins regardless of the angle).

#ifndef RECOVERED_LOCKON_CHECK_AUTO_CPP
#define RECOVERED_LOCKON_CHECK_AUTO_CPP

#include "include/vu0.h"

class classPAD;
class classPLAYER;
class classADJ_SCR_MAN;

class classOBJ_MODEL {
public:
    unsigned char mAttr;                // +0x0
    unsigned char mType;                // +0x1
    unsigned char _pad_2[0x30 - 2];
    unsigned long mCondition;           // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                      // +0x300
    unsigned char _pad_304[0x450 - 0x304];
    unsigned char mLock_group;          // +0x450
    unsigned char _pad_451;
    unsigned char mLock_mask;           // +0x452
    unsigned char _pad_453[0x6c2 - 0x453];
    unsigned char mPad_no;              // +0x6c2
    unsigned char _pad_6c3[0x700 - 0x6c3];
    sceVu0FVECTOR mLock_pos_auto;       // +0x700
    sceVu0FVECTOR mLock_pos;            // +0x710
    signed char mLock_work;             // +0x720
    signed char mLock_work_auto;        // +0x721
    signed char mLock_work_sv;          // +0x722
    unsigned char mLock_keep;           // +0x723
    unsigned short mLock_timer;         // +0x724
    short mLock_ang;                    // +0x726
};

class LOCKON_WORK {
public:
    unsigned char _pad_0;
    signed char mWork_no;               // +0x1
    unsigned char mFlag;                // +0x2
    unsigned char mPrio;                // +0x3
    classOBJ_MODEL *mpModel;            // +0x4
    unsigned char _pad_8[0x10 - 0x8];
    sceVu0FVECTOR mPos;                 // +0x10
    unsigned char _pad_20[0x10];
    float mRange;                       // +0x30
};

class LOCKON_WORK_QUE {
public:
    void *pRel_lockon_class;
    LOCKON_WORK *pLockon_work;
};

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    classADJ_SCR_MAN *mpAdj;            // +0x408
    unsigned int mAdj_attr;             // +0x40c
    classOBJ_MODEL *lockon_check_auto(classOBJ_MODEL *pObj0);
};

extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

classOBJ_MODEL *classLOCKON_MAN::lockon_check_auto(classOBJ_MODEL *pObj0)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    classOBJ_MODEL *pObj1;
    classPLAYER *pPl;
    sceVu0FVECTOR fpos0;
    sceVu0FVECTOR fpos1;
    sceVu0FVECTOR pos_sv = { 0.0f, 0.0f, 0.0f, 1.0f };
    float dist1;
    float dist0;
    int prio1;
    int prio0;
    int cnt;
    int work_no;

    pObj1 = 0;
    dist1 = 500.0f;
    prio1 = 1;
    if (mQue_entry_num[mRead_que_no] == 0) {
        return 0;
    }
    fpos0[0] = pObj0->mPos[0];
    fpos0[1] = pObj0->mPos[1] + 0.95f * pObj0->mHeight;
    fpos0[2] = pObj0->mPos[2];
    fpos0[3] = 1.0f;
    pQue = mLockon_work_que[mRead_que_no];
    for (cnt = 0; cnt < mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (!pQue->pRel_lockon_class) continue;
        if (!(pLock = pQue->pLockon_work)) continue;
        if (!(pLock->mFlag & 1)) continue;
        if (pObj0 == pLock->mpModel) continue;
        switch (pLock->mpModel->mType) {
        case 0:
        case 2:
        case 1:
            if (!(pObj0->mLock_mask & (1 << pLock->mpModel->mLock_group))) continue;
        }
        dist0 = Vu0_distance(pLock->mPos, pObj0->mPos);
        prio0 = pLock->mPrio;
        if (pLock->mpModel->mCondition & 8) prio0++;
        if (prio1 < prio0) continue;
        if (!(dist0 < pLock->mRange)) continue;
        if (!(prio0 < prio1 && dist0 < 180.0f)) {
            if (!(dist0 < dist1)) continue;
            if (ABS(Dir_diff_get(Dir_get(pObj0->mPos[0], pObj0->mPos[2], pLock->mpModel->mPos[0], pLock->mpModel->mPos[2]), pObj0->mDir_y)) >= 1536) continue;
        }
        sceVu0CopyVector(fpos1, pLock->mPos);
        if (Adj_scr_line_check(mpAdj, mAdj_attr | 9, fpos0, fpos1, 0, 0)) continue;
        prio1 = prio0;
        dist1 = dist0;
        Vu0CopyVectorMoveI(pos_sv, fpos1);
        work_no = pLock->mWork_no;
        pObj1 = pLock->mpModel;
    }
    sceVu0CopyVector(pObj0->mLock_pos_auto, pos_sv);
    pObj0->mLock_work_auto = work_no;
    return pObj1;
}

#endif
