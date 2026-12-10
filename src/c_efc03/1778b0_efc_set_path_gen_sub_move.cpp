// Recovered from c_efc03.cpp: efc_set_path_gen_sub_move at 0x1778b0, 776 bytes.

// Recovered from c_efc03.cpp: classEFC_SET_GENERATOR_SUB::efc_set_path_gen_sub_move at 0x1778b0, 776 bytes.
// Per-frame move of a generator that follows a path. It runs the common move
// and counts down the life (raising flag 0x8000 when either ends). It advances
// the rotation and steps the path timer by its speed, wrapping on looping
// paths and otherwise stopping at either end. Then it places the generator at
// the path offset for its angle, plus the connected owner's angle when there
// is one, transformed by the owner's joint, world or effect matrix as the
// connect flags say, plus its base position.

#ifndef RECOVERED_EFC_SET_PATH_GEN_SUB_MOVE_CPP
#define RECOVERED_EFC_SET_PATH_GEN_SUB_MOVE_CPP

#include "include/vu0.h"

struct EFC_PATH_DATA {
    unsigned char mNum;             // +0x0
};

struct EFC_SET_PATH_PARAM {
    unsigned char mType;            // +0x0
    unsigned char mFlag;            // +0x1
    unsigned short mTimer;          // +0x2
    unsigned char _pad_4[8];
    EFC_PATH_DATA *pPath;           // +0xc
};

struct EFC_CON_CHARA {
    unsigned char _pad_0[0xb0];
    short mAng[2];                  // +0xb0
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpJnt_mat;       // +0xe0
};

struct EFC_CON_MODEL {
    sceVu0FMATRIX mWorld;           // +0x0
};

struct EFC_CON_EFFECT {
    unsigned char _pad_0[0x48];
    short mAng[4];                  // +0x48
};

struct SPR_WORK {
    sceVu0FVECTOR mVec;             // 0x70000000
    unsigned char _pad_10[0x1f0];
    sceVu0FMATRIX mMat;             // 0x70000200
    unsigned char _pad_240[0x40];
    short mAng[4];                  // 0x70000280
};
#define SPR ((SPR_WORK *)0x70000000)

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;             // +0x10
    unsigned char _pad_12[0x12];
    short m24;                      // +0x24
    short m26;                      // +0x26
    unsigned char _pad_28[0x18];
    void *mpCon;                    // +0x40
    unsigned char _pad_44[4];
    short mAng[4];                  // +0x48
    sceVu0FVECTOR mPos;             // +0x50
    EFC_SET_PATH_PARAM mParam;      // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mBase;            // +0x80
    unsigned char _pad_90[0xe];
    short m9E;                      // +0x9e
    unsigned char _pad_a0[9];
    signed char mTimer_spd_add;     // +0xa9
    unsigned char mMat_no;          // +0xaa
    unsigned char mCalc_flag;       // +0xab
    short mAC;                      // +0xac
    short mTimer_spd;               // +0xae

    unsigned int efc_set_generator_sub_move_common(void);
    void efc_set_path_gen_sub_move(void);
};

void calc_efc_set_path_ofs(EFC_SET_PATH_PARAM *pParam, short *ang, float *ofs);
void Vu0_make_matrix_YXZ(float (*m)[4], short *ang);

static inline int efc_con_ang_get(classEFC_SET_GENERATOR_SUB *pEfc)
{
    if (((pEfc->mCalc_flag >> 2) & 3) == 3) {
        switch (pEfc->mCalc_flag & 3) {
        case 1:
            return ((EFC_CON_CHARA *)pEfc->mpCon)->mAng[0] | (((EFC_CON_CHARA *)pEfc->mpCon)->mAng[1] << 16);
        case 3:
            return *(int *)((EFC_CON_EFFECT *)pEfc->mpCon)->mAng;
        }
    }
    return 0;
}

static inline void efc_con_mat_apply(void *pCon, unsigned char Mat_no, unsigned char Calc_flag)
{
    if (((Calc_flag >> 2) & 3) == 2) {
        switch (Calc_flag & 3) {
        case 1:
            sceVu0ApplyMatrix(SPR->mVec, ((EFC_CON_CHARA *)pCon)->mpJnt_mat[Mat_no], SPR->mVec);
            break;
        case 2:
            sceVu0ApplyMatrix(SPR->mVec, ((EFC_CON_MODEL *)pCon)->mWorld, SPR->mVec);
            break;
        case 3:
            Vu0_make_matrix_YXZ(SPR->mMat, ((EFC_CON_EFFECT *)pCon)->mAng);
            sceVu0ApplyMatrix(SPR->mVec, SPR->mMat, SPR->mVec);
            break;
        }
    }
}

void classEFC_SET_GENERATOR_SUB::efc_set_path_gen_sub_move(void)
{
    EFC_SET_PATH_PARAM * pParam;
    int temp;
    int timer;

    if (efc_set_generator_sub_move_common() == 0) {
        m10 |= 0x8000;
        return;
    }
    temp = m24 + mAC;
    if (temp <= 0) {
        m10 |= 0x8000;
        return;
    }
    m24 = temp;
    m26 = (unsigned short)(m26 + m9E) & 0xfff;
    pParam = &mParam;
    if (!(pParam->mFlag & 0x80)) {
        timer = pParam->mTimer;
        if (pParam->mFlag & 2) {
            temp = pParam->pPath->mNum * 1000 - 1;
        } else {
            temp = (pParam->pPath->mNum - 1) * 1000 - 1;
        }
        timer += mTimer_spd;
        mTimer_spd += mTimer_spd_add;
        if (timer < 0) {
            if (pParam->mFlag & 2) {
                timer += temp;
            } else {
                pParam->mFlag |= 0x80;
                timer = 0;
            }
        } else if (temp < timer) {
            if (pParam->mFlag & 2) {
                timer -= temp;
            } else {
                timer = temp;
                pParam->mFlag |= 0x80;
            }
        }
        pParam->mTimer = timer;
    }
    if (mpCon) {
        *(int *)SPR->mAng = efc_con_ang_get(this);
        SPR->mAng[0] += mAng[0];
        SPR->mAng[1] += mAng[1];
    } else {
        *(int *)SPR->mAng = *(int *)mAng;
    }
    SPR->mAng[2] = 0;
    calc_efc_set_path_ofs(pParam, SPR->mAng, SPR->mVec);
    if (mpCon) {
        efc_con_mat_apply(mpCon, mMat_no, mCalc_flag);
    }
    Vu0AddVector(mPos, SPR->mVec, mBase);
}

#endif
