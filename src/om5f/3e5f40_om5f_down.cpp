// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail om5f.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Recovered from om5f.cpp: om5f_down at 0x3e5f40, 2300 bytes.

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
    unsigned char _pad_c2[0xe0 - 0xc2];
};

struct OM5F_FREE {
    unsigned char _pad_0[0x8];
    int mRot;                      // +0x08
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
    _JNT_WK mJnt[3];               // +0xe0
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
    unsigned char _pad_3a6[0x4cd - 0x3a6];
    signed char mMuteki_flag;      // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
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


class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};
class classEFFECT;
extern classRANDOM DAT_00544840;
extern "C" void next_table(classRANDOM *);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_tbl_efc(unsigned short, unsigned short, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

struct OM5F_TBL {
    sceVu0FVECTOR mPos;            // +0x00
    unsigned short m10;            // +0x10
    unsigned short m12;            // +0x12
    unsigned short m14;
    unsigned short m16;            // +0x16
    unsigned char _pad_18[8];
};
extern OM5F_TBL DAT_00488810[];

inline float rand_float(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return 2.3283064e-10f * y;
}

// Width times a centred random factor, done in double as retail does.
inline float rand_scatter(float w, float r) { return w * (r - 0.5); }
inline void flag_set(int no)
{
    DAT_00552230[(unsigned int)no >> 5] |= 1 << (no & 0x1f);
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

void om5f_down(classOM * pOm)
{
    classMODEL * pMod = (classMODEL *)pOm->mMod;
    _JNT_WK * pJnt = &pOm->mpDat->mJnt[0];
    _JNT_WK * pJnt2 = &pOm->mpDat->mJnt[2];
    _JNT_WK * pJnt3 = &pOm->mpDat->mJnt[1];
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;
    classOM * pOm2;

    pOm->mMuteki_flag = 1;
    switch (pOm->mRno3) {
    case 0:
        pOf->mTimer += 25344;
        pOf->mRot += pOf->mTimer;
        pJnt->mRot = (pOf->mRot >> 16) & 0xfff;
        if (pOf->mRot >= DAT_00488810[pOm->mFree0].m10 << 16) {
            pJnt->mRot = DAT_00488810[pOm->mFree0].m10;
            pOf->mRot = DAT_00488810[pOm->mFree0].m10 << 16;
            pOf->mTimer = -(pOf->mTimer / 6);
            pOm2 = malloc((classWORK_MAN *)&DAT_004e69e0, 8, 123, 0, 0);
            if (pOm2) {
                sceVu0ApplyMatrix(pOm2->mWpos, ((MAT_WK *)((int *)pMod)[0x90 / 4])->mMat, DAT_00488810[pOm->mFree0].mPos);
                pOm2->mWpos[0] += rand_scatter(Vu0IntToFloat(DAT_00488810[pOm->mFree0].m16), rand_float(&DAT_00544840));
                pOm2->mWpos[1] += rand_scatter(Vu0IntToFloat(DAT_00488810[pOm->mFree0].m16), rand_float(&DAT_00544840));
                pOm2->mWpos[2] += rand_scatter(Vu0IntToFloat(DAT_00488810[pOm->mFree0].m16), rand_float(&DAT_00544840));
                pOm2->mFree0 = 3;
                pOm2->mKind = pOm->mKind;
            }
            flag_set(pOm->mFree0 + 126);
            pOm->mRno3++;
            se_call(0x35f0b00, pOm, pOm->mPos, 0, 0, 0);
            switch (pOm->mFree0) {
            case 0:
                Set_tbl_efc(70, 0, 0x8000);
                Set_tbl_efc(70, 1, 0x8000);
                Set_tbl_efc(70, 2, 0x8000);
                break;
            case 1:
                Set_tbl_efc(70, 7, 0x8000);
                Set_tbl_efc(70, 8, 0x8000);
                Set_tbl_efc(70, 9, 0x8000);
                break;
            case 2:
                Set_tbl_efc(70, 14, 0x8000);
                Set_tbl_efc(70, 15, 0x8000);
                Set_tbl_efc(70, 16, 0x8000);
                Set_tbl_efc(70, 17, 0x8000);
                Set_tbl_efc(70, 18, 0x8000);
                Set_tbl_efc(70, 19, 0x8000);
                break;
            }
        }
        break;
    case 1:
        pOf->mTimer += 25344;
        pOf->mRot += pOf->mTimer;
        pJnt->mRot = (pOf->mRot >> 16) & 0xfff;
        if (pOf->mRot >= DAT_00488810[pOm->mFree0].m10 << 16) {
            pJnt->mRot = DAT_00488810[pOm->mFree0].m10;
            pOf->mRot = 0;
            pOf->mTimer = 0x1bbc00;
            pOm->mRno3++;
            se_call(0x45f0b00, pOm, pOm->mPos, 0, 0, 0);
            switch (pOm->mFree0) {
            case 0:
                Set_tbl_efc(70, 3, 0x8000);
                break;
            case 1:
                Set_tbl_efc(70, 10, 0x8000);
                break;
            }
        }
        break;
    case 2:
        pOf->mTimer += 0x16300;
        pOf->mRot += pOf->mTimer;
        pJnt3->mRot = (pOf->mRot >> 16) & 0xfff;
        if (pOf->mRot >= DAT_00488810[pOm->mFree0].m12 << 16) {
            pJnt3->mRot = DAT_00488810[pOm->mFree0].m12;
            pOf->mTimer = 0;
            pOm->mRno3++;
        }
        break;
    case 3:
        om5f_remove_scr(pOm);
        om5f_set_scr(pOm, 2);
        flag_set(pOm->mFree0 + 118);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        break;
    }
    pJnt2->mRot = pJnt->mRot * 21;
    Om_jnt_make_matrix(pJnt);
    Om_jnt_make_matrix(pJnt2);
    Om_jnt_make_matrix(pJnt3);
}
