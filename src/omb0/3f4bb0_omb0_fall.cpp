// Recovered from omb0.cpp: omb0_fall at 0x3f4bb0, 632 bytes.

#ifndef RECOVERED_OMB0_FALL_CPP
#define RECOVERED_OMB0_FALL_CPP

// Recovered from omb0.cpp: omb0_fall at 0x3f4bb0, 632 bytes.
// Object b0 (a gate) falling. Step 0 clears the fall speed and allows two
// bounces. Step 1 waits for event flag mFree0 + 74, then plays the release
// sound, sets the floor height to 0 and removes the collision boxes. Step 2
// falls under gravity (0.8 per frame) onto the floor. Each landing either
// raises dust, bounces back up at a third of the speed and plays the landing
// sound, or, on the last bounce, adds the collision boxes back around joint 1
// and switches to the closed state. Joint 1's matrices are rebuilt every frame.

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;
class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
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
};

struct OMB0_FREE {
    float mFloor_y;                 // +0x0
    unsigned char mAdd_flag;        // +0x4
    unsigned char mBound;           // +0x5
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
    unsigned char _pad_e0[0x164];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x524];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_00494100[4];
extern float DAT_00494110[4];
extern unsigned int DAT_00552230[];
void Om_jnt_make_matrix(_JNT_WK *pJnt);
void se_call_obj_door(unsigned char no, unsigned int pObj);
classEFFECT * Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *pos,
                                  unsigned char a, unsigned char b, unsigned int attr);

static inline unsigned int omb0_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

static inline void omb0_adj_add(classOM *pOm, classMODEL *pMod)
{
    OMB0_FREE *pOf = (OMB0_FREE *)pOm->mOm_free;
    _JNT_WK *pJnt = &pMod->mpJnt[1];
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

static inline void omb0_adj_remove(classOM *pOm)
{
    OMB0_FREE *pOf = (OMB0_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void omb0_fall(classOM * pOm)
{
    OMB0_FREE * pOf;
    classMODEL * pMod;
    _JNT_WK * pJnt;

    pOf = (OMB0_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pJnt = &pMod->mpJnt[1];
    switch (pOm->mRno3) {
    case 0:
        pOm->mSpd_y = 0.0f;
        pOf->mBound = 2;
        pOm->mRno3++;
    case 1:
        if (omb0_flag_check(pOm->mFree0 + 74)) {
            se_call_obj_door(8, (unsigned int)pOm);
            pOf->mFloor_y = 0.0f;
            pOm->mRno3++;
            omb0_adj_remove(pOm);
        }
        break;
    case 2:
        pOm->mSpd_y -= 0.8f;
        pJnt->mMat[3][1] += pOm->mSpd_y;
        if (pJnt->mMat[3][1] <= pOf->mFloor_y) {
            pJnt->mMat[3][1] = pOf->mFloor_y;
            if (--pOf->mBound == 0) {
                omb0_adj_add(pOm, pMod);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 1;
                pOm->mRno3 = 0;
            } else {
                Set_all_tbl_efc_obj(66, (classOBJ_MODEL *)pOm, 0, 1, 9, 0x108000);
                pOm->mSpd_y = -(pOm->mSpd_y / 3.0f);
                se_call_obj_door(7, (unsigned int)pOm);
            }
        }
        break;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
