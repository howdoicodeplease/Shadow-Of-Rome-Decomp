// Recovered from area0c7.cpp: area0c7_init at 0x3df660, 1328 bytes.

#ifndef RECOVERED_AREA0C7_INIT_CPP
#define RECOVERED_AREA0C7_INIT_CPP

#include "include/vu0.h"

class classLOCKON_MAN;
class classHEAP;
class AREA_FIRE_TBL;
class EFC_SET_DATA;

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x28];
    unsigned char m28;                  // +0x28
    unsigned char _pad_29[0x50 - 0x29];
};

class classMODEL_SCR {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;          // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MD_PARTS_WORK *mpParts;             // +0x78
    unsigned char _pad_7c[0x1c4 - 0x7c];
    sceVu0FMATRIX *mpLc;                // +0x1c4
    void set_local_matrix(unsigned int, sceVu0FMATRIX);
};

struct BG_MODEL {
    unsigned char _pad_0[0x10];
    classMODEL_SCR *pModel;             // +0x10
    unsigned char _pad_14[0x2220 - 0x14];
};

struct AREA0C7_WORK {
    sceVu0FMATRIX mat;                  // +0x00
    sceVu0FVECTOR pos;                  // +0x40
    float m50;
    float m54;
    float m58;
    float m5c;
    short m60;
    short m62;
    short m64;
    short m66;
    sceVu0FMATRIX *pMat0;               // +0x68
    sceVu0FMATRIX *pMat1;               // +0x6c
};

struct AREA0C7_INFO {
    AREA0C7_WORK *mpWork;               // +0x10
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    short m18;
    short m1a;
    short m1c;
    short m1e;
    int m20;
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA0C7_INFO mInfo;                 // +0x10
};

extern unsigned int DAT_0055223c;
extern AREA_FIRE_TBL DAT_00488210;
extern classLOCKON_MAN DAT_004e7080;
extern BG_MODEL DAT_004c45b0[];
extern unsigned char DAT_004c45b9;
extern classMODEL_SCR *DAT_004c45c0;
extern classMODEL_SCR *DAT_004c67e0;
extern classHEAP DAT_004bd6c0;
extern EFC_SET_DATA *DAT_00486900[];
extern EFC_SET_DATA *DAT_004875c0[];
extern EFC_SET_DATA *DAT_004881a0[];
extern float DAT_00488310[];
extern float DAT_00488320[];

extern "C" unsigned char *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);
extern "C" void pl_check_model_set__15classLOCKON_MANFi(classLOCKON_MAN *, int);
void corvus_fence_set(unsigned char);
void Area_fire_set(AREA_FIRE_TBL *, unsigned int);
void Set_mat_package_effect(EFC_SET_DATA **, sceVu0FMATRIX *, float *, unsigned char, unsigned int);
void Kill_floor_set(float *, float *, int);

void area0c7_init(classAREA *pArea)
{
    AREA0C7_INFO *pInfo = &pArea->mInfo;
    AREA0C7_WORK *pWk1;
    AREA0C7_WORK *pWk2;
    AREA0C7_WORK *pWk3;
    AREA0C7_WORK *pWk;
    sceVu0FMATRIX mat;
    int j;
    int i;
    unsigned char flag;

    if (DAT_0055223c & 0x8000000) corvus_fence_set(1);
    Area_fire_set(&DAT_00488210, 256);
    pl_check_model_set__15classLOCKON_MANFi(&DAT_004e7080, 0);
    pInfo->m14 = 0;
    for (i = 0; i < DAT_004c45b9; i++) {
        flag = 0;
        for (j = 0; j < DAT_004c45b0[i].pModel->mParts_num; j++) {
            flag |= DAT_004c45b0[i].pModel->mpParts[j].m28;
        }
        switch (i) {
        case 0:
            if ((flag & 0xf) != 0xf) return;
            break;
        case 1:
            if ((flag & 0xf) != 0xf) return;
            break;
        }
    }
    if (i == 2) {
        pInfo->mpWork = (AREA0C7_WORK *)malloc__9classHEAPFUii(&DAT_004bd6c0, 0x1c0, 16);
        pWk = pInfo->mpWork;
        if (pWk) {
            pWk1 = &pWk[1];
            pWk2 = &pWk[2];
            pWk3 = &pWk[3];
            sceVu0UnitMatrix(mat);
            sceVu0UnitMatrix(pWk[0].mat);
            sceVu0UnitMatrix(pWk1->mat);
            sceVu0UnitMatrix(pWk2->mat);
            sceVu0UnitMatrix(pWk3->mat);

            DAT_004c45c0->set_local_matrix(0, mat);
            DAT_004c67e0->set_local_matrix(0, mat);
            pWk[0].pMat0 = DAT_004c45c0->mpLc;
            pWk[0].pMat1 = DAT_004c67e0->mpLc;
            pWk[0].pos[0] = pWk[0].mat[3][0] = 650.0f;
            pWk[0].pos[1] = pWk[0].mat[3][1] = -500.0f;
            pWk[0].pos[2] = pWk[0].mat[3][2] = 1560.0f;
            pWk[0].m58 = 0.0f;
            pWk[0].m50 = 0.0f;
            pWk[0].m54 = 1.8f;
            pWk[0].m64 = 0;
            pWk[0].m62 = 0;
            pWk[0].m60 = 0;

            DAT_004c45c0->set_local_matrix(1, mat);
            DAT_004c67e0->set_local_matrix(1, mat);
            pWk1->pMat0 = DAT_004c45c0->mpLc + 1;
            pWk1->pMat1 = DAT_004c67e0->mpLc + 1;
            pWk1->pos[0] = 6140.0f;
            pWk1->pos[1] = -500.0f;
            pWk1->pos[2] = -2500.0f;
            pWk1->mat[3][0] = -14000.0f;
            pWk1->mat[3][1] = -500.0f;
            pWk1->mat[3][2] = -2500.0f;
            pWk1->m58 = 0.0f;
            pWk1->m58 = 0.0f;
            pWk1->m50 = 0.0f;
            pWk1->m64 = 0;
            pWk1->m62 = 0;
            pWk1->m60 = 0;

            DAT_004c45c0->set_local_matrix(2, mat);
            DAT_004c67e0->set_local_matrix(2, mat);
            pWk2->pMat0 = DAT_004c45c0->mpLc + 2;
            pWk2->pMat1 = DAT_004c67e0->mpLc + 2;
            pWk2->pos[0] = 12600.0f;
            pWk2->pos[1] = -500.0f;
            pWk2->pos[2] = -3500.0f;
            pWk2->mat[3][0] = 12600.0f;
            pWk2->mat[3][1] = -500.0f;
            pWk2->mat[3][2] = -3500.0f;
            pWk2->m58 = 0.0f;
            pWk2->m58 = 0.0f;
            pWk2->m50 = 0.0f;
            pWk2->m62 = 0;
            pWk2->m60 = 0;
            pWk2->m64 = 352;

            DAT_004c45c0->set_local_matrix(3, mat);
            DAT_004c67e0->set_local_matrix(3, mat);
            pWk3->pMat0 = DAT_004c45c0->mpLc + 3;
            pWk3->pMat1 = DAT_004c67e0->mpLc + 3;
            pWk3->pos[0] = 0.0f;
            pWk3->pos[1] = -500.0f;
            pWk3->pos[2] = 6700.0f;
            pWk3->mat[3][0] = 0.0f;
            pWk3->mat[3][1] = -500.0f;
            pWk3->mat[3][2] = 6700.0f;
            pWk3->m58 = 0.0f;
            pWk3->m58 = 0.0f;
            pWk3->m50 = 0.0f;
            pWk3->m64 = 0;
            pWk3->m62 = 0;
            pWk3->m60 = 0;

            pInfo->m14 = 1;
            pInfo->m15 = 0;
            pInfo->m16 = 0;
            pInfo->m17 = 0;
            pInfo->m18 = 0;
            pInfo->m1a = 0;
            pInfo->m1c = 0;
            pInfo->m1e = 0;
            pInfo->m20 = 0;
            Set_mat_package_effect(DAT_00486900, DAT_004c45c0->mpLc, 0, 10, 1);
            Set_mat_package_effect(DAT_004875c0, DAT_004c45c0->mpLc + 1, 0, 10, 1);
            Set_mat_package_effect(DAT_004881a0, DAT_004c45c0->mpLc + 2, 0, 10, 1);
            Kill_floor_set(DAT_00488310, DAT_00488320, 0);
        }
    }
}

#endif
