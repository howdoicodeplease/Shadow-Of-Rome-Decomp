// Recovered from area0c9.cpp: area0c9_ship_init at 0x3de0a0, 936 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0C9_SHIP_INIT_CPP
#define RECOVERED_AREA0C9_SHIP_INIT_CPP

// area0c9_ship_init at 0x3de0a0, 936 bytes (area0c9.cpp).
// Once both background models have all four part flags set, allocates the
// three ship works, attaches each to its local matrix (0, 2 and 3) of the
// two background models, resets each ship's matrix and motion values, and
// starts the ship work (as in area0c7_init).

#include "include/vu0.h"

class classHEAP;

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

struct AREA0C9_SHIP {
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

struct AREA0C9_INFO {
    AREA0C9_SHIP *mpWork;               // +0x10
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
    AREA0C9_INFO mInfo;                 // +0x10
};

extern BG_MODEL DAT_004c45b0[];
extern unsigned char DAT_004c45b9;
extern classMODEL_SCR *DAT_004c45c0;
extern classMODEL_SCR *DAT_004c67e0;
extern classHEAP DAT_004bd6c0;

extern "C" unsigned char *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);

void area0c9_ship_init(classAREA *pArea)
{
    AREA0C9_INFO *pInfo = &pArea->mInfo;
    AREA0C9_SHIP *pWk;
    sceVu0FMATRIX mat;
    int j;
    int i;
    unsigned char flag;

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
        pInfo->mpWork = (AREA0C9_SHIP *)malloc__9classHEAPFUii(&DAT_004bd6c0, 0x150, 16);
        if (pInfo->mpWork) {
            sceVu0UnitMatrix(mat);

            pWk = pInfo->mpWork;
            DAT_004c45c0->set_local_matrix(0, mat);
            DAT_004c67e0->set_local_matrix(0, mat);
            pWk->pMat0 = DAT_004c45c0->mpLc;
            pWk->pMat1 = DAT_004c67e0->mpLc;
            sceVu0UnitMatrix(pWk->mat);
            pWk->pos[0] = pWk->mat[3][0] = 0.0f;
            pWk->pos[1] = pWk->mat[3][1] = 0.0f;
            pWk->pos[2] = pWk->mat[3][2] = 0.0f;
            pWk->m58 = 0.0f;
            pWk->m50 = 0.0f;
            pWk->m54 = 1.8f;
            pWk->m64 = 0;
            pWk->m62 = 0;
            pWk->m60 = 0;

            pWk = &pInfo->mpWork[1];
            DAT_004c45c0->set_local_matrix(2, mat);
            DAT_004c67e0->set_local_matrix(2, mat);
            pWk->pMat0 = DAT_004c45c0->mpLc + 2;
            pWk->pMat1 = DAT_004c67e0->mpLc + 2;
            sceVu0UnitMatrix(pWk->mat);
            pWk->pos[0] = pWk->mat[3][0] = 0.0f;
            pWk->pos[1] = pWk->mat[3][1] = 0.0f;
            pWk->pos[2] = pWk->mat[3][2] = 0.0f;
            pWk->m58 = 0.0f;
            pWk->m50 = 0.0f;
            pWk->m54 = 1.8f;
            pWk->m64 = 0;
            pWk->m62 = 0;
            pWk->m60 = 0;

            pWk = &pInfo->mpWork[2];
            DAT_004c45c0->set_local_matrix(3, mat);
            DAT_004c67e0->set_local_matrix(3, mat);
            pWk->pMat0 = DAT_004c45c0->mpLc + 3;
            pWk->pMat1 = DAT_004c67e0->mpLc + 3;
            sceVu0UnitMatrix(pWk->mat);
            pWk->pos[0] = pWk->mat[3][0] = 0.0f;
            pWk->pos[1] = pWk->mat[3][1] = 0.0f;
            pWk->pos[2] = pWk->mat[3][2] = 0.0f;
            pWk->m58 = 0.0f;
            pWk->m50 = 0.0f;
            pWk->m54 = 1.8f;
            pWk->m64 = 0;
            pWk->m62 = 0;
            pWk->m60 = 0;

            pInfo->m14 = 1;
            pInfo->m15 = 0;
            pInfo->m16 = 0;
            pInfo->m17 = 0;
            pInfo->m18 = 0;
            pInfo->m1a = 0;
            pInfo->m1c = 0;
            pInfo->m1e = 0;
            pInfo->m20 = 1;
        }
    }
}

#endif
