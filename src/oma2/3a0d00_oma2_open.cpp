// Recovered from oma2.cpp: oma2_open at 0x3a0d00, 900 bytes.
// opening sequence for object a2

// Recovered from oma2.cpp: oma2_open at 0x3a0d00, 900 bytes.
// Opening sequence for object a2. While its timer runs it shakes around its
// rest position by up to 5 units; then it settles, plays the door sound and
// starts falling: every 7 frames it puffs effect 66, and its joint drops by
// a speed that grows by 0.8 a frame up to 15. Once below its base height it
// removes its two collision boxes and waits 120 frames before returning to
// the object's idle state. The joint matrices are rebuilt every frame.

#ifndef RECOVERED_OMA2_OPEN_CPP
#define RECOVERED_OMA2_OPEN_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mTrans;           // +0x30
    unsigned char _pad_40[0xa0];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x30];
    _JNT_WK *mpJnt;                 // +0x80
    unsigned char _pad_84[0x7c];
};

struct OMA2_FREE {
    unsigned char _pad_0[4];
    int mAdd_flag;                  // +0x4
    float mBase_y;                  // +0x8
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_150[0xf0];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x20];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x18];
    unsigned int mAdj_flag;         // +0x28c
    unsigned char _pad_290[0x100];
    sceVu0FVECTOR mRest_pos;        // +0x390
    unsigned char _pad_3a0[0x3cc];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
};

extern classRANDOM DAT_00544840;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;

extern "C" void next_table(classRANDOM *);
void se_call_obj_door(unsigned char no, unsigned int work);
classEFFECT *Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *ofs,
                                 unsigned char jnt, unsigned char type, unsigned int attr);
void Om_jnt_make_matrix(_JNT_WK *pJnt);

// Mersenne Twister draw as a float in [0, 1).
inline float rand_float(classRANDOM *pRnd)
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

// Removes the object's two collision boxes if they were added.
static inline void oma2_adj_remove(classOM *pOm)
{
    OMA2_FREE *pOf = (OMA2_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0) {
        if (pOm->mpFree != 0) {
            DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
            DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
            pOf->mAdd_flag = 0;
        }
    }
}

void oma2_open(classOM *pOm)
{
    OMA2_FREE *pOf = (OMA2_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;

    switch (pOm->mRno3) {
    case 0:
        if (pOm->mTimer0-- != 0) {
            pMod->mPos[0] = pOm->mRest_pos[0] + 5.0f * rand_float(&DAT_00544840);
            pMod->mPos[2] = pOm->mRest_pos[2] + 5.0f * rand_float(&DAT_00544840);
        } else {
            sceVu0CopyVector(pMod->mPos, pOm->mRest_pos);
            se_call_obj_door(6, (unsigned int)pOm);
            pOm->mRno3 = 1;
            pMod->mFlag |= 8;
        }
        break;
    case 1:
        if (--pOm->mTimer1 == 0) {
            pOm->mTimer1 = 7;
            Set_all_tbl_efc_obj(66, (classOBJ_MODEL *)pOm, 0, 0, 9, 0x108000);
        }
        Vu0AddVector(pMod->mpJnt[1].mTrans, pOm->mSpd, pMod->mpJnt[1].mTrans);
        if (!(pMod->mpJnt[1].mTrans[1] <= pOf->mBase_y)) {
            pOm->mSpd[1] -= 0.8f;
            if (pOm->mSpd[1] < -15.0f) {
                pOm->mSpd[1] = -15.0f;
            }
        } else {
            oma2_adj_remove(pOm);
            pOm->mAdj_flag |= 1;
            pOm->mTimer0 = 120;
            pOm->mRno3 = 2;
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
    Om_jnt_make_matrix(&pMod->mpJnt[1]);
}

#endif
