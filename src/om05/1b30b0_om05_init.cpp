// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail om05.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

#ifndef RECOVERED_OM05_INIT_CPP
#define RECOVERED_OM05_INIT_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classHIT;
class classLOCKON;
class classMODEL;
class classOBJ_MODEL;
class classWORK_CORE;
class classWORLD_ROUTE;
class classACT_ATR;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0x64];
    short mAttr;                    // +0x64
};

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
};

struct LOCKON_WORK;

struct OM05_FREE {
    sceVu0FVECTOR mPos;             // +0x00
    int m10;                        // +0x10
    ACT_ATR_PARAM * mpAtr;          // +0x14
    unsigned char _pad_18[2];
    short mTimer;                   // +0x1a
    unsigned char m1c;              // +0x1c
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[1];
    unsigned char mKind; // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char mFree1; // +0x19
    unsigned char mFree2; // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    unsigned char mModel[0x40];     // +0x50
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    void * mpMat;                   // +0xe0
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight; // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max; // +0x380
    short mLife; // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    unsigned char mHit[0xc];        // +0x430
    unsigned char mLockon[0x10];    // +0x43c
    unsigned char _pad_44c[0x5a8 - 0x44c];
    unsigned short mCheck_need_item[4]; // +0x5a8
    unsigned char _pad_5b0[0x76c - 0x5b0];
    char * mpFree; // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[0x80];   // +0x780
};

extern classACT_ATR DAT_004e8080;
extern int DAT_004c8a60;
extern int DAT_004c8ad0;
extern int DAT_00526f50;
extern unsigned int DAT_00552230[];
extern unsigned int DAT_00437550[];
extern float DAT_00437560[];
extern float DAT_00437570[];
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" ACT_ATR_PARAM * hit_set(classACT_ATR *, unsigned char, unsigned char, float *, float, short, short, unsigned short, void *, unsigned char);
extern "C" HIT_WORK * init(classHIT *, classOM *, int);
extern "C" HIT_WORK * hit_work_set(classHIT *, int, int, classOM *, float *, float *, float, float, int, float);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" LOCKON_WORK * FUN_00173760(classLOCKON *, classOM *, int);
extern "C" LOCKON_WORK * lockon_work_set(classLOCKON *, int, unsigned char, unsigned char, void *, float *, float);
extern "C" unsigned int * add_fence_model(classADJ_SCR_MAN *, classOM *, ADJ_SCR_PRIM_HANDLE *, float *, int, float, float, float, float, float, float, int, int);
extern "C" unsigned int * add_tetra_model(classADJ_SCR_MAN *, classOM *, ADJ_SCR_PRIM_HANDLE *, float *, int, float *, float *, int, int);
extern "C" int area_rect_suspend_set(classWORLD_ROUTE *, int, int, void *, float *, float *);
extern "C" void set_parts_disp_control(classMODEL *, unsigned char, unsigned char, unsigned char);
extern "C" void parts_disp_change(classMODEL *, int, int);

#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))

void om05_init(classOM * pOm)
{
    sceVu0FVECTOR pos;
    OM05_FREE * pOf = (OM05_FREE *)pOm->mOm_free;
    unsigned char type;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    FLAG_CLR(DAT_00552230, DAT_00437550[pOm->mFree0 & 3]);
    pOf->m10 = 0;
    pOf->m1c = 0;
    pos[0] = pOm->mPos[0];
    pos[1] = 50.0 + pOm->mPos[1];
    pos[2] = pOm->mPos[2];
    pOf->mpAtr = hit_set(&DAT_004e8080, 1, 0, pos, 150.0f, 0, 0, 1, 0, pOm->mFree0 & 3);
    if (!pOf->mpAtr) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOf->mpAtr->mAttr = 259;
    sceVu0CopyVector(pOf->mPos, pOm->mPos);
    pOf->mPos[1] += 120.0f;
    init((classHIT *)pOm->mHit, pOm, 1);
    hit_work_set((classHIT *)pOm->mHit, 0, 5, pOm, pOm->mPos, pOf->mPos, 70.0f, 70.0f, 3, 1.0f);
    get_hit_work_adr((classHIT *)pOm->mHit, 0)->mAttr = 0x0a20000000000000UL;
    FUN_00173760((classLOCKON *)pOm->mLockon, pOm, 1);
    lockon_work_set((classLOCKON *)pOm->mLockon, 0, 1, 0, 0, pOm->mPos, 0.0f);
    if (!pOm->mFree2) {
        add_fence_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree, pOm->mPos, pOm->mRot_y,
                        -55.0f, -55.0f, 55.0f, 55.0f, 0.0f, 220.0f, 0, 15);
        add_fence_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12), pOm->mPos, pOm->mRot_y,
                        -55.0f, -55.0f, 55.0f, 55.0f, 0.0f, 220.0f, 0, 15);
        {
            sceVu0FVECTOR rad0 = {-55.0f, -1.0f, -55.0f, 1.0f};
            sceVu0FVECTOR rad1 = {55.0f, 0.0f, 55.0f, 1.0f};
            sceVu0FVECTOR pos2;

            sceVu0CopyVector(pos2, pOm->mPos);
            pos2[1] += 220.0f;
            add_tetra_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 24), pos2, pOm->mRot_y, rad0, rad1, 0, 1);
        }
        pOm->mFree2 = 1;
    }
    pOf->m1c = 1;
    area_rect_suspend_set((classWORLD_ROUTE *)&DAT_00526f50, 1, -1, pOm->mpMat, DAT_00437560, DAT_00437570);
    pOm->mWeight = 1000;
    pOm->mCheck_need_item[0] = pOm->mKind;
    pOm->mFree1 = 0;
    pOm->mLife = 1000;
    pOm->mLife_max = 1000;
    type = pOm->mFree1;
    switch (type) {
    case 0:
    case 1:
    case 2:
        set_parts_disp_control((classMODEL *)pOm->mModel, pOm->mGroup, pOm->mId, type);
        break;
    case 3:
        parts_disp_change((classMODEL *)pOm->mModel, 1, 21);
        break;
    }
    pOf->mTimer = RAND_STEP() & 0x7f;
}

#endif
