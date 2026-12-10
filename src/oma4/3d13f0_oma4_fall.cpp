// Recovered from oma4.cpp: oma4_fall at 0x3d13f0, 420 bytes.
// big10 clean C

// Recovered from oma4.cpp: oma4_fall at 0x3d13f0.
// Object a4 falling: step 0 starts the fall (effect 66, door sound 6, model
// flag 8); step 1 falls under gravity (0.8 per frame) down to 50 units below
// its type's height, then removes its collision boxes and waits 90 frames;
// step 2 switches to state 1/2 when the wait is over.

#ifndef RECOVERED_OMA4_FALL_CPP
#define RECOVERED_OMA4_FALL_CPP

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

struct OMA4_FREE {
    unsigned char _pad_0[4];
    unsigned char mAdd_flag;        // +0x4
    unsigned char _pad_5;
    unsigned char mType;            // +0x6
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
extern OMA4_TYPE DAT_004854a4[];

void Om_jnt_make_matrix(_JNT_WK *pJnt);
void se_call_obj_door(unsigned char no, unsigned int pObj);
classEFFECT * Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *pos,
                                  unsigned char a, unsigned char b, unsigned int attr);

static inline void oma4_adj_remove(classOM *pOm)
{
    OMA4_FREE *pOf = (OMA4_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void oma4_fall(classOM *pOm)
{
    OMA4_FREE *pOf;
    classMODEL *pMod;
    _JNT_WK *pJnt;

    pOf = (OMA4_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pJnt = &pMod->mpJnt[1];
    switch (pOm->mRno3) {
    case 0:
        pOm->mSpd_y = 0.0f;
        pOm->mRno3++;
        Set_all_tbl_efc_obj(66, (classOBJ_MODEL *)pOm, 0, 0, 9, 0x108000);
        se_call_obj_door(6, (unsigned int)pOm);
        pMod->mFlag |= 8;
    case 1:
        pOm->mSpd_y -= 0.8f;
        pJnt->mMat[3][1] += pOm->mSpd_y;
        if (pJnt->mMat[3][1] <= -(50.0f + DAT_004854a4[pOf->mType].mHeight)) {
            pJnt->mMat[3][1] = -(50.0f + DAT_004854a4[pOf->mType].mHeight);
            oma4_adj_remove(pOm);
            pOm->mTimer0 = 90;
            pOm->mRno3++;
        }
        break;
    case 2:
        if (--pOm->mTimer0 == 0) {
            pOm->mRno0 = 1;
            pOm->mRno1 = 2;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
