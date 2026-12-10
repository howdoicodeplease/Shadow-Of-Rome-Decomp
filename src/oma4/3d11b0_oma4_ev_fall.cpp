// Recovered from oma4.cpp: oma4_ev_fall at 0x3d11b0, 564 bytes.
// big10 clean C

// oma4_ev_fall at 0x3d11b0, 564 bytes (event version of oma4_fall).
// Object a4 dropped by an event: finds the floor below it (or -300 when
// there is none), falls with gravity, bounces once with a dust effect and
// the door sound, then sets its collision boxes back up.

#ifndef RECOVERED_OMA4_EV_FALL_CPP
#define RECOVERED_OMA4_EV_FALL_CPP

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
    int floor_height_check(float *pos, float (*pos_out)[4], float (*norm)[4]);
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

struct OMA4_FREE {
    float mFloor_y;                 // +0x0
    unsigned char mAdd_flag;        // +0x4
    unsigned char mBound;           // +0x5
    unsigned char mType;            // +0x6
};

struct OMA4_ADJ {
    sceVu0FVECTOR mRad0;            // +0x0
    sceVu0FVECTOR mRad1;            // +0x10
};

struct OMA4_TYPE {
    float mHeight;                  // +0x0
    unsigned char _pad_4[0x1c];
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
    unsigned char _pad_248[0x28];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4fa];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern OMA4_ADJ DAT_00485490[];

void Om_jnt_make_matrix(_JNT_WK *pJnt);
void se_call_obj_door(unsigned char no, unsigned int pObj);
classEFFECT * Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *pos,
                                  unsigned char a, unsigned char b, unsigned int attr);

static inline void oma4_adj_add(classOM *pOm)
{
    OMA4_FREE *pOf = (OMA4_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_00485490[pOf->mType].mRad0, DAT_00485490[pOf->mType].mRad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_00485490[pOf->mType].mRad0, DAT_00485490[pOf->mType].mRad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void oma4_adj_remove(classOM *pOm)
{
    OMA4_FREE *pOf = (OMA4_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void oma4_ev_fall(classOM *pOm)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR norm;
    OMA4_FREE *pOf;
    classMODEL *pMod;
    _JNT_WK *pJnt;

    pOf = (OMA4_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pJnt = &pMod->mpJnt[1];
    switch (pOm->mRno3) {
    case 0:
        pOm->mSpd_y = 0.0f;
        pOf->mBound = 2;
        pOm->mRno3++;
        se_call_obj_door(8, (unsigned int)pOm);
        if (DAT_004c8a60.floor_height_check(pMod->mPos, &pos, &norm)) {
            pOf->mFloor_y = pos[1] - pMod->mPos[1];
        } else {
            pOf->mFloor_y = -300.0f;
        }
    case 1:
        pOm->mSpd_y -= 0.8f;
        pJnt->mMat[3][1] += pOm->mSpd_y;
        if (pJnt->mMat[3][1] <= pOf->mFloor_y) {
            pJnt->mMat[3][1] = pOf->mFloor_y;
            if (--pOf->mBound == 0) {
                oma4_adj_add(pOm);
                pOm->mRno3++;
            } else {
                Set_all_tbl_efc_obj(66, (classOBJ_MODEL *)pOm, 0, 1, 9, 0x108000);
                pOm->mSpd_y = -(pOm->mSpd_y / 3.0f);
                se_call_obj_door(7, (unsigned int)pOm);
            }
        }
        break;
    case 2:
        pOm->mRno3++;
        break;
    case 3:
        break;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
