// Recovered from omb0.cpp: omb0_init at 0x3f4e90, 552 bytes.

#ifndef RECOVERED_OMB0_INIT_CPP
#define RECOVERED_OMB0_INIT_CPP

// Recovered from omb0.cpp: omb0_init at 0x3f4e90, 552 bytes.
// Sets up object b0 (a gate): by its two event flags it starts open (raised
// 400 units), already falling, or closed and raised. It enables its model,
// hides part 21, sets its weight, registers its adjust box on its second
// matrix and, once, adds its collision boxes around joint 1.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
struct ADJ_OBJ_WORK;

class classADJ_OBJ {
public:
    unsigned char _pad_0[0x10];
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(float (*pSize)[4], float (*pMat)[4][4], float (*pOffset)[4]);
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0xa0];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x1c];
    _JNT_WK *mpJnt;                 // +0x80
    unsigned char _pad_84[0xc];
    float (*mpWmat)[4][4];          // +0x90

    void parts_disp_change(int no, int ctrl);
};

struct OMB0_FREE {
    unsigned char _pad_0[4];
    unsigned char mAdd_flag;        // +0x4
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_f0[0x180];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_290[0x74];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x466];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_00494100[4];
extern float DAT_00494110[4];
extern float DAT_00494120[4];
extern float DAT_00494130[4];
extern unsigned int DAT_00552230[];
void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline unsigned int omb0_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

static inline void omb0_adj_add(classOM *pOm)
{
    OMB0_FREE *pOf = (OMB0_FREE *)pOm->mOm_free;
    _JNT_WK *pJnt = &pOm->mModel.mpJnt[1];
    sceVu0FVECTOR pos;

    if (pOf->mAdd_flag == 0) {
        Vu0AddVector(pos, pJnt->mMat[3], pOm->mModel.mPos);
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pos, pOm->mModel.mDir_y, DAT_00494100, DAT_00494110, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pos, pOm->mModel.mDir_y, DAT_00494100, DAT_00494110, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void omb0_init(classOM * pOm)
{
    OMB0_FREE * pOf;
    classMODEL * pMod;
    _JNT_WK * pJnt;

    pJnt = &pOm->mModel.mpJnt[1];
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    if (omb0_flag_check(pOm->mFree0 + 70)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        pJnt->mMat[0][13] = pJnt->mMat[0][13] + 400.0f;
    } else if (omb0_flag_check(pOm->mFree0 + 74)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
    } else {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        pJnt->mMat[0][13] = pJnt->mMat[0][13] + 400.0f;
    }
    pMod->mFlag |= 4;
    pMod->parts_disp_change(0, 21);
    pOm->mWeight = 200;
    pOm->mAdj.init((classWORK_CORE *)pOm, 1, 12386);
    pOm->mAdj.work_set((float (*)[4])DAT_00494120, pMod->mpWmat + 1, (float (*)[4])DAT_00494130);
    omb0_adj_add(pOm);
    Om_jnt_make_matrix(pJnt);
}

#endif
