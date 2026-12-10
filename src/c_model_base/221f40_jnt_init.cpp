// Recovered from c_model_base.cpp: jnt_init at 0x221f40, 376 bytes.
// jnt_init: joint setup loop, pInv_mat block local

#ifndef RECOVERED_JNT_INIT_CPP
#define RECOVERED_JNT_INIT_CPP

// classMODEL_BASE::jnt_init (0x221f40): sets up every joint of a model:
// local matrix at the joint's offset, inverse bind matrix, and the parent
// matrix it hangs from (the model's own matrix for a root joint, the unit
// matrix for joint type 8).

#include "include/vu0.h"

class _JNT_WK {
public:
    float L_m[3][4];
    float Pos_x;
    float Pos_y;
    float Pos_z;
    float Pos_w;
    float Inv_mat[4][4];
    float Hokan_mat[4][4];
    short Dir_x;
    short Dir_y;
    short Dir_z;
    short Dir_w;
    float Rot_z;
    unsigned char _pad1_4[4];
    float ((*pOya_mat)[4])[4];
    unsigned char Be_flg;
    unsigned char nOya;
    unsigned short Attr;
    unsigned char _pad2_8[8];
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;
    unsigned int mAttribute_old;
    unsigned char _pad1_8[8];
    float mDir_mat[4][4];
    float mOld_x;
    float mOld_y;
    float mOld_z;
    float mOld_w;
    short mDir_x;
    short mDir_y;
    short mDir_z;
    short mDir_w;
    unsigned short mParts_num;
    unsigned short mJnt_num;
    unsigned char *mpJnt_parent;
    unsigned char *mpJnt_info;
    float (*mpJnt_offset)[4];
    void *mpMod;
    void *mpParts;
    _JNT_WK *mpJnt;
    float mCenter_r;
    float (*mpCenter)[4];
    void *mpTex_handle;
    float ((*mpWmat)[4])[4];

    void jnt_init();
};

extern float DAT_004d3af0[4][4];

void classMODEL_BASE::jnt_init()
{
    _JNT_WK *pJnt;
    _JNT_WK *pJnt_end;
    float (*pOfs)[4];
    unsigned char *pOya;
    unsigned char *pInfo;

    pJnt = mpJnt;
    pOfs = mpJnt_offset;
    pOya = mpJnt_parent;
    pInfo = mpJnt_info;
    pJnt_end = pJnt + mJnt_num;
    do {
        pJnt->Be_flg = 1;
        pJnt->Attr = 0;
        pJnt->nOya = *pOya;
        *(int *)&pJnt->Rot_z = 0;
        *(int *)&pJnt->Dir_z = 0;
        *(int *)&pJnt->Dir_x = 0;
        sceVu0UnitMatrix((float (*)[4])pJnt->L_m);
        float (*pInv_mat)[4] = pJnt->Inv_mat;
        pJnt->Pos_x = (*pOfs)[0];
        pJnt->Pos_y = (*pOfs)[1];
        pJnt->Pos_z = (*pOfs)[2];
        pJnt->Pos_w = 1.0f;
        sceVu0UnitMatrix(pInv_mat);
        sceVu0ScaleVector(pInv_mat[3], *pOfs, -1.0f);
        pInv_mat[3][3] = 1.0f;
        if (*pInfo == 8) {
            sceVu0UnitMatrix(pInv_mat);
            pJnt->pOya_mat = &DAT_004d3af0;
        } else if (pJnt->nOya == 255) {
            pJnt->pOya_mat = (float (*)[4][4])mDir_mat;
        } else {
            sceVu0MulMatrix(pInv_mat, mpJnt[pJnt->nOya].Inv_mat, pInv_mat);
            pJnt->pOya_mat = &mpWmat[pJnt->nOya];
        }
        pJnt++;
        pOya++;
        pInfo++;
        pOfs++;
    } while (pJnt < pJnt_end);
}

#endif
