// Recovered from em40.cpp: em40_model_ctrl at 0x336f60, 656 bytes.
// small clean C

#ifndef RECOVERED_EM40_MODEL_CTRL_CPP
#define RECOVERED_EM40_MODEL_CTRL_CPP

#include "include/vu0.h"

struct ADJ_OBJ_WORK {
    unsigned char mFlag;            // +0x0
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[0xc];
    unsigned int mAttr;             // +0xc
    ADJ_OBJ_WORK *work_adr_get(int no);
    void offset_set(float x, float y, float z, int no);
};

class classADJ_SCR {
public:
    void offset_set(float x, float y, float z, int no);
};

struct EM40_FREE {
    signed char mInit;              // +0x0
    unsigned char mHide_flag;       // +0x1
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX *mpBase;          // +0xe0
    unsigned char _pad_e4[0x280 - 0xe4];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_290[0x3b0 - 0x290];
    classADJ_SCR mAdj_scr;          // +0x3b0
    unsigned char _pad_3b1[0x730 - 0x3b1];
    signed char m730;               // +0x730
    unsigned char _pad_731[0x9a0 - 0x731];
    EM40_FREE mFree;                // +0x9a0
};

extern signed char DAT_004b15a8[] __attribute__((section(".sdata")));
extern void Vu0_make_matrix_Y(sceVu0FMATRIX, short);

static inline void em40_adj_offset_set(classEMNPC_EX *pEm, EM40_FREE *pFree, float *vec, sceVu0FMATRIX mat, int no)
{
    ADJ_OBJ_WORK *pAowk;

    vec[1] = 0.0f;
    Vu0_make_matrix_Y(mat, -pEm->mAng_y);
    sceVu0ApplyMatrix(vec, mat, vec);
    pAowk = pEm->mAdj_obj.work_adr_get(no);
    if (pAowk) {
        if ((pFree->mHide_flag & (1 << no)) && pFree->mHide_flag != 255) {
            pAowk->mFlag = 0;
        } else {
            pAowk->mFlag = 1;
        }
    }
    pEm->mAdj_obj.offset_set(vec[0], vec[1], vec[2], no);
    pEm->mAdj_scr.offset_set(vec[0], vec[1], vec[2], no);
}

void em40_model_ctrl(classEMNPC_EX *pEm)
{
    int i;
    int no;
    int jnt_no2;
    sceVu0FVECTOR vec;
    sceVu0FMATRIX mat;
    EM40_FREE *pFree;

    pFree = &pEm->mFree;
    if (pFree->mInit) {
        no = 0;
        for (i = 0; i < 3; i++) {
            int jnt_no = DAT_004b15a8[i];

            sceVu0SubVector(vec, pEm->mpBase[jnt_no][3], pEm->mPos);
            em40_adj_offset_set(pEm, pFree, vec, mat, no);
            no++;
            jnt_no2 = DAT_004b15a8[i + 1];
            if (jnt_no2 != -1) {
                sceVu0InterVector(vec, pEm->mpBase[jnt_no][3], pEm->mpBase[jnt_no2][3], 0.5f);
                sceVu0SubVector(vec, vec, pEm->mPos);
                em40_adj_offset_set(pEm, pFree, vec, mat, no);
                no++;
            }
        }
    } else {
        pEm->m730 |= 3;
        pFree->mInit = 1;
    }
    if (pFree->mHide_flag == 255) {
        pEm->mAdj_obj.mAttr |= 0x800;
    } else {
        pEm->mAdj_obj.mAttr &= ~0x800;
    }
    pFree->mHide_flag = 0;
}

#endif
