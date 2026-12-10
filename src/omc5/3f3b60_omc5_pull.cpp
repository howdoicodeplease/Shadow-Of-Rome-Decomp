// Recovered from omc5.cpp: omc5_pull at 0x3f3b60, 740 bytes.

#ifndef RECOVERED_OMC5_PULL_CPP
#define RECOVERED_OMC5_PULL_CPP

// Recovered from omc5.cpp: omc5_pull at 0x3f3b60, 740 bytes.
// Object c5 being pulled. While the attacker keeps holding it (condition bit
// 53), joint 1 turns to face the attacker; after a wait set by the attack
// type it starts the pull sound and raises joint 1 a little each frame for
// the set number of frames. Then it sets its event flag, adds its collision
// boxes once and finishes. If the attacker lets go it drops joint 1 back,
// re-enables its action point and returns to the wait state.

#include "include/vu0.h"

class classWORK_CORE;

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
    unsigned char _pad_0[0x34];
    float mPos_y;                   // +0x34
    unsigned char _pad_38[0x8a];
    short mRot_y;                   // +0xc2
    unsigned char _pad_c4[0x1c];
};

struct OMC5_TARGET {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct OMC5_ATTACKER {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
};

struct OMC5_FREE {
    unsigned char _pad_0[4];
    OMC5_TARGET *pTarget;           // +0x4
    unsigned char _pad_8[4];
    OMC5_ATTACKER *pAttacker;       // +0xc
    unsigned char mAdd_flag;        // +0x10
    unsigned char mAtk;             // +0x11
};

struct OMC5_JNT_PARAM {
    unsigned short mWait;
    unsigned short mNum;
    float mRate;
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
    unsigned char _pad_e0[0x190];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4fa];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern OMC5_JNT_PARAM DAT_00494080[];
extern unsigned int DAT_00552230[];

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);
int Dir_get(float x0, float z0, float x1, float z1);
void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline void omc5_adj_add(classOM *pOm)
{
    OMC5_FREE *pOf = (OMC5_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -13.0f, 0.0f, -13.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 13.0f, 50.0f, 13.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void omc5_flag_set(unsigned int no)
{
    DAT_00552230[no >> 5] |= 1 << (no & 31);
}

void omc5_pull(classOM *pOm)
{
    OMC5_FREE *pOf;
    classMODEL *pMod;
    _JNT_WK *pJnt;

    pOf = (OMC5_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pJnt = &pMod->mpJnt[1];
    if (!(pOf->pAttacker->mCondition & 0x20000000000000)) {
        pJnt->mPos_y = 0.0f;
        if (pOf->pTarget != 0) {
            pOf->pTarget->mFlag &= ~2;
        }
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        se_call(0x2520b00, (unsigned int)pOm, pOm->mModel.mPos, 0, 0, 0);
    } else {
        pJnt->mRot_y = (short)Dir_get(pMod->mPos[0], pMod->mPos[2], pOf->pAttacker->mPos[0], pOf->pAttacker->mPos[2]) - pMod->mDir_y;
        switch (pOm->mRno3) {
        case 0:
            pOm->mTimer0 = DAT_00494080[pOf->mAtk].mWait;
            pOm->mRno3++;
        case 1:
            if (--pOm->mTimer0 == 0) {
                pOm->mTimer0 = DAT_00494080[pOf->mAtk].mNum;
                pOm->mRno3++;
                se_call(0x1520b00, (unsigned int)pOm, pOm->mModel.mPos, 0, 0, 0);
            }
            break;
        case 2:
            pJnt->mPos_y += DAT_00494080[pOf->mAtk].mRate;
            if (--pOm->mTimer0 == 0) {
                omc5_flag_set(pOm->mFree0 + 144);
                omc5_adj_add(pOm);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 2;
                pOm->mRno3 = 0;
                Se_kill(0x1520b00, (unsigned int)pOm);
            }
            break;
        }
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
