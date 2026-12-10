// Recovered from omaf.cpp: omaf_fall at 0x3f43b0, 600 bytes.
// group2: from omb0_fall; adj add/remove inlines

// omaf_fall at 0x3f43b0, 600 bytes.

#ifndef RECOVERED_OMAF_FALL_CPP
#define RECOVERED_OMAF_FALL_CPP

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

struct OMAF_FREE {
    unsigned char mAdd_flag;        // +0x0
    unsigned char m1;               // +0x1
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
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x120];
    float m394;                     // +0x394
    unsigned char _pad_398[0x3d4];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_004940d0[4];
extern float DAT_004940e0[4];
void se_call_obj_door(unsigned char no, unsigned int pObj);
classEFFECT * Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *pos,
                                  unsigned char a, unsigned char b, unsigned int attr);

static inline void omaf_adj_add(classOM *pOm)
{
    OMAF_FREE *pOf = (OMAF_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, DAT_004940d0, DAT_004940e0, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, DAT_004940d0, DAT_004940e0, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void omaf_adj_remove(classOM *pOm)
{
    OMAF_FREE *pOf = (OMAF_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void omaf_fall(classOM * pOm)
{
    OMAF_FREE * pOf;
    classMODEL * pMod;
    sceVu0FVECTOR pos;

    pOf = (OMAF_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    switch (pOm->mRno3) {
    case 0:
        pOm->mTimer0 = 20;
        pOm->mTimer1 = 1;
        pOm->mRno3++;
        se_call_obj_door(6, (unsigned int)pOm);
    case 1:
        if (--pOm->mTimer1 == 0) {
            pOm->mTimer1 = 1000;
            pos[0] = 0.0f;
            pos[1] = pOm->m394 - pOm->mModel.mPos[1];
            pos[2] = 0.0f;
            pos[3] = 1.0f;
            Set_all_tbl_efc_obj(66, (classOBJ_MODEL *)pOm, pos, 0, 9, 0x108000);
        }
        pMod->mPos[1] += pOm->mSpd_y;
        if (--pOm->mTimer0 == 0) {
            if (pOf->m1 < 4) {
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 0;
                pOm->mRno3 = 0;
                omaf_adj_remove(pOm);
                omaf_adj_add(pOm);
                se_call_obj_door(11, (unsigned int)pOm);
            } else {
                omaf_adj_remove(pOm);
                pOm->mRno0 = 1;
                pOm->mRno1 = 2;
                pOm->mRno2 = 0;
                pOm->mRno3 = 0;
            }
        }
        break;
    }
}

#endif
