// Recovered from area0c5.cpp: area0c5_init_ship at 0x399030, 1028 bytes.
// big10 clean C

// area0c5_init_ship at 0x399030, 1028 bytes (after area0c9_ship_init).

#ifndef RECOVERED_AREA0C5_INIT_SHIP_CPP
#define RECOVERED_AREA0C5_INIT_SHIP_CPP

// Waits until both background models have every part loaded, then
// allocates the two ship works, hooks them to the local matrices of joints
// 0 and 2 of both ship models, places them, starts the ship sound (or the
// wreck state) and attaches the wake effects.

#include "include/vu0.h"

class classHEAP;
struct EFC_SET_DATA;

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

struct AREA0C5_SHIP {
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

struct AREA0C5_WORK {
    unsigned char m0;
    unsigned char m1;
    short m2;
    AREA0C5_SHIP *ps;                   // +0x4
    unsigned int m8;
    short mc;
    short me;
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA0C5_WORK mWork;                 // +0x10
};

extern BG_MODEL DAT_004c45b0[];
extern unsigned char DAT_004c45b9;
extern classMODEL_SCR *DAT_004c45c0;
extern classMODEL_SCR *DAT_004c67e0;
extern classHEAP DAT_004bd6c0;
extern unsigned char DAT_004be2f4;
extern unsigned int DAT_0055223c;
extern EFC_SET_DATA *DAT_0047f6e0[];
extern EFC_SET_DATA *DAT_00480fe0[];

extern "C" unsigned char *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void Set_mat_package_effect(EFC_SET_DATA **, sceVu0FMATRIX *, float *, unsigned char, unsigned int);

void area0c5_init_ship(classAREA *pArea, int)
{
    AREA0C5_WORK *pw = &pArea->mWork;
    AREA0C5_SHIP *ps2;
    sceVu0FMATRIX mat;
    int j;
    int i;
    unsigned char unit;
    sceVu0FVECTOR se_tmp;

    pw->m0 = 0;
    for (i = 0; i < DAT_004c45b9; i++) {
        unit = 0;
        for (j = 0; j < DAT_004c45b0[i].pModel->mParts_num; j++) {
            unit |= DAT_004c45b0[i].pModel->mpParts[j].m28;
        }
        if ((unit & 7) != 7) return;
    }
    if (i == 2) {
        pw->ps = (AREA0C5_SHIP *)malloc__9classHEAPFUii(&DAT_004bd6c0, 224, 16);
        if (pw->ps) {
            AREA0C5_SHIP *ps = pw->ps;
            ps2 = ps + 1;
            sceVu0UnitMatrix(mat);
            sceVu0UnitMatrix(ps->mat);
            sceVu0UnitMatrix(ps2->mat);

            DAT_004c45c0->set_local_matrix(0, mat);
            DAT_004c67e0->set_local_matrix(0, mat);
            ps->pMat0 = DAT_004c45c0->mpLc;
            ps->pMat1 = DAT_004c67e0->mpLc;
            ps->pos[0] = ps->mat[3][0] = 1750.0f;
            ps->pos[1] = ps->mat[3][1] = -500.0f;
            ps->pos[2] = ps->mat[3][2] = 9300.0f;
            ps->m58 = 0.0f;
            ps->m50 = 0.0f;
            ps->m54 = 2.2f;
            ps->m64 = 0;
            ps->m62 = 0;
            ps->m60 = 0;

            DAT_004c45c0->set_local_matrix(2, mat);
            DAT_004c67e0->set_local_matrix(2, mat);
            ps2->pMat0 = DAT_004c45c0->mpLc + 2;
            ps2->pMat1 = DAT_004c67e0->mpLc + 2;
            ps2->pos[0] = -500.0f;
            ps2->pos[1] = -500.0f;
            ps2->pos[2] = 6000.0f;
            if (DAT_004be2f4 == 0) {
                ps2->mat[3][0] = -700.0f;
                ps2->mat[3][2] = 14800.0f;
            } else {
                ps2->mat[3][0] = -500.0f;
                ps2->mat[3][2] = 6000.0f;
            }
            ps2->mat[3][1] = -500.0f;
            ps2->m58 = 0.0f;
            ps2->m54 = 0.0f;
            ps2->m50 = 0.0f;
            ps2->m64 = 0;
            ps2->m62 = 0;
            ps2->m60 = 0;

            pw->m0 = 1;
            pw->m2 = 0;
            pw->m8 = 0;
            pw->mc = 0;
            pw->me = 0;
            if (DAT_0055223c & 0x400000) {
                pw->m1 = 3;
                pw->m8 |= 8;
            } else if (DAT_004be2f4 == 0) {
                pw->m1 = 0;
                se_tmp[0] = ps2->mat[3][0];
                se_tmp[1] = ps2->mat[3][1];
                se_tmp[2] = ps2->mat[3][2];
                se_tmp[3] = 1.0f;
                se_call(0x3c0c00, 3153, se_tmp, 0, 0, 0);
            } else {
                pw->m1 = 3;
                pw->m8 |= 0x80000008;
            }
            Set_mat_package_effect(DAT_0047f6e0, DAT_004c45c0->mpLc, 0, 10, 1);
            Set_mat_package_effect(DAT_00480fe0, DAT_004c45c0->mpLc + 2, 0, 10, 1);
        }
    }
}

#endif
