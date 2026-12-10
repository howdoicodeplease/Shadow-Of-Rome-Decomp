// Recovered from om5f.cpp: om5f_wait2 at 0x3e5ba0, 924 bytes.
// om5f_wait2

#ifndef RECOVERED_OM5F_WAIT2_CPP
#define RECOVERED_OM5F_WAIT2_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classMODEL;
class classWORK_CORE;
class classWORK_MAN;
class classWORLD_ROUTE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;            // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    short mRot;                    // +0xc0
};

struct OM5F_FREE {
    unsigned char _pad_0[0xc];
    int mTimer;                    // +0x0c
    int mAdd_flag;                 // +0x10
    unsigned char mNum0;           // +0x14
    unsigned char mNum1;           // +0x15
};

struct MAT_WK {
    unsigned char _pad_0[0x40];
    sceVu0FMATRIX mMat;            // +0x40
};

struct MODEL_DAT {
    unsigned char _pad_0[0xe0];
    _JNT_WK mJnt;                  // +0xe0
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;           // +0x4
    unsigned char mSet_no;         // +0x5
    unsigned char _pad_6[0x14 - 6];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char mFree0;          // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    unsigned char mMod[0x40];      // +0x50 (classMODEL)
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb0 - 0xa0];
    short mRot[4];                 // +0xb0
    unsigned char _pad_b8[0xd0 - 0xb8];
    MODEL_DAT * mpDat;             // +0xd0
    unsigned char _pad_d4[0xe0 - 0xd4];
    MAT_WK * mpMat;                // +0xe0
    unsigned char _pad_e4[0x390 - 0xe4];
    sceVu0FVECTOR mWpos;           // +0x390
    short mAng[3];                 // +0x3a0
    unsigned char _pad_3a6[0x76c - 0x3a6];
    ADJ_SCR_PRIM_HANDLE * mpFree;  // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mFree[0x80];     // +0x780
};

extern int DAT_004c8ad0;
extern int DAT_004c8a60;
extern unsigned int DAT_00552230[];
extern int DAT_004e69e0;
extern int DAT_00526f50;
extern float DAT_00488a10[];
extern float DAT_00488a20[];

extern "C" void remove_add_model(classADJ_SCR_MAN *, ADJ_SCR_PRIM_HANDLE *);
extern "C" void om5f_set_scr(classOM *, unsigned char);
extern "C" classOM * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" int corvus_fence_set(unsigned char);
extern "C" void set_parts_disp(classMODEL *, classWORK_CORE *);
extern "C" int area_rect_suspend_set(classWORLD_ROUTE *, int, int, float *, int, float *, float *);

inline int flag_check(int no)
{
    unsigned int t = DAT_00552230[(unsigned int)no >> 5];
    unsigned int bit = 1U << (no & 0x1f);

    return t & bit;
}

inline void om5f_remove_scr(classOM * pOm)
{
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;
    int i;

    if (pOf->mAdd_flag && pOm->mpFree) {
        for (i = 0; i < pOf->mNum0; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8ad0, &pOm->mpFree[i]);
        }
        for (i = 0; i < pOf->mNum1; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8a60, &pOm->mpFree[i] + pOf->mNum0);
        }
        pOf->mAdd_flag = 0;
    }
}

void om5f_wait2(classOM * pOm)
{
    sceVu0FVECTOR pos;
    classMODEL * pMod = (classMODEL *)pOm->mMod;
    _JNT_WK * pJnt = &pOm->mpDat->mJnt;
    classOM * pOm2;

    switch (pOm->mRno3) {
    case 0:
        om5f_remove_scr(pOm);
        om5f_set_scr(pOm, 2);
        pOm->mRno3++;
    case 1:
        if (flag_check(pOm->mFree0 + 122)) {
            pOm2 = malloc((classWORK_MAN *)&DAT_004e69e0, 8, 41, 0, 0);
            if (pOm2) {
                pos[0] = 0.0f;
                pos[1] = 1230.0f;
                pos[2] = 0.0f;
                pos[3] = 1.0f;
                sceVu0ApplyMatrix(pOm2->mWpos, ((MAT_WK *)((int *)pMod)[0x90 / 4])->mMat, pos);
                pOm2->mFree0 = pOm->mFree0;
                pOm->mRno3++;
            }
            corvus_fence_set(pOm->mFree0);
        }
        break;
    case 2:
        if (flag_check(pOm->mFree0 + 130)) {
            pOm2 = malloc((classWORK_MAN *)&DAT_004e69e0, 8, 122, 0, 0);
            if (pOm2) {
                Vu0AddVector(pOm2->mWpos, pOm->mPos, pJnt->mPos);
                pOm2->mAng[0] = pJnt->mRot;
                pOm2->mAng[1] = pOm->mRot[1];
                pOm2->mAng[2] = 0;
                pOm2->mFree0 = 2;
                pOm2->mKind = pOm->mKind;
                pOm2->mSet_no = pOm->mSet_no;
            }
            pOm->mKind += 2;
            set_parts_disp(pMod, (classWORK_CORE *)pOm);
            om5f_remove_scr(pOm);
            om5f_set_scr(pOm, 3);
            area_rect_suspend_set((classWORLD_ROUTE *)&DAT_00526f50, 1, -1, pOm->mPos, pOm->mRot[1], DAT_00488a10, DAT_00488a20);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 3;
            pOm->mRno3 = 0;
        }
        break;
    }
}

#endif
