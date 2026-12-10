// Recovered from c_adj_scr_man.cpp: new_model_entry at 0x1461c0, 996 bytes.
// temp vectors as one sceVu0FVECTOR vv[2] array (hoists &vv[1] to s6); gmin/gmax init as a k loop

#ifndef RECOVERED_NEW_MODEL_ENTRY_CPP
#define RECOVERED_NEW_MODEL_ENTRY_CPP

#include "include/vu0.h"

class classHEAP;

struct SCA_CORE_HEAD {
    short vtx_num;          // +0x00
    short poly_num;         // +0x02
    int _pad_4;
    float min[3];           // +0x08
    float max[3];           // +0x14
    signed char div;        // +0x20
};

struct SCA_POLY {
    int m0;
    int m4;
    int m8;
    int _pad_c;
    int m10;
    int _pad_14;
    short vtx[3];           // +0x18
    short _pad_1e;
};

struct ADJ_SCR_PRIM_POLY3 {
    ADJ_SCR_PRIM_POLY3 *pPrev;   // +0x00
    ADJ_SCR_PRIM_POLY3 *pNext;   // +0x04
    unsigned short id;           // +0x08
    unsigned char m0a;
    unsigned char _pad_b;
    int m0c;
    int m10;
    int m14;
    int m18;
    unsigned int m1c;            // +0x1c
    int m20;
    int m24;
    int m28;
    int _pad_2c;
    sceVu0FVECTOR nor;           // +0x30
    sceVu0FVECTOR vtx[3];        // +0x40
};

struct ADJ_SCR_MODEL_WORK {
    unsigned int poly_num;       // +0x00
    int vtx_num;                 // +0x04
    ADJ_SCR_PRIM_POLY3 *pPoly;   // +0x08
    int _pad_c[2];
    ADJ_SCR_MODEL_WORK *pPrev;   // +0x14
    ADJ_SCR_MODEL_WORK *pNext;   // +0x18
    int _pad_1c;
};

class classADJ_SCR_MAN {
public:
    float min[4];                // +0x00
    float max[4];                // +0x10
    float div0[4];               // +0x20
    float div1[4];               // +0x30
    short div_num0;              // +0x40
    short div_num1;              // +0x42
    unsigned char _pad_44[0x58 - 0x44];
    ADJ_SCR_MODEL_WORK *pTop;    // +0x58
    ADJ_SCR_MODEL_WORK *pLast;   // +0x5c
    int _pad_60;
    float (*pVertex)[3];         // +0x64
    SCA_POLY *pPoly_src;         // +0x68
    ADJ_SCR_MODEL_WORK *new_model_entry(signed char *pEntry_adr);
    int work_grid_list_create(ADJ_SCR_MODEL_WORK *pWork, int grid_type, int div_num);
};

extern classHEAP DAT_004bd6c0;

extern "C" void *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);
extern "C" void *memset(void *, int, unsigned int);
void Adj_scr_ex_grid_bit_get(classADJ_SCR_MAN *, float *, float *, unsigned int *);

ADJ_SCR_MODEL_WORK *classADJ_SCR_MAN::new_model_entry(signed char *pEntry_adr)
{
    SCA_CORE_HEAD *pHead;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_PRIM_POLY3 *pPoly3_last;
    SCA_POLY *pPoly_src;
    ADJ_SCR_MODEL_WORK *pWork;
    int i;
    int j;
    int k;
    int prim_id;
    sceVu0FVECTOR gmax;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR vv[2];

    pHead = (SCA_CORE_HEAD *)(pEntry_adr + *(int *)(pEntry_adr + 16));
    div_num0 = pHead->div;
    div_num1 = 24;
    for (i = 0; i < 3; i++) {
        min[i] = pHead->min[i];
        max[i] = pHead->max[i];
        div0[i] = (max[i] - min[i]) / (float)div_num0;
        div1[i] = (max[i] - min[i]) / (float)div_num1;
    }
    if (pHead->poly_num == 0) return 0;
    pWork = (ADJ_SCR_MODEL_WORK *)malloc__9classHEAPFUii(&DAT_004bd6c0, 32, 16);
    if (pWork == 0) {
        pWork = 0;
    } else {
        memset(pWork, 0, 32);
        pWork->pNext = 0;
        pWork->pPrev = pLast;
        if (pLast == 0)
            pTop = pWork;
        else
            pLast->pNext = pWork;
        pLast = pWork;
    }
    if (pWork == 0) return 0;
    pWork->vtx_num = pHead->vtx_num;
    pWork->poly_num = pHead->poly_num;
    pVertex = (float (*)[3])((char *)pHead + 40);
    pPoly_src = (SCA_POLY *)(pVertex + pWork->vtx_num);
    this->pPoly_src = pPoly_src;
    pPoly3 = pWork->pPoly = (ADJ_SCR_PRIM_POLY3 *)malloc__9classHEAPFUii(&DAT_004bd6c0, pWork->poly_num * sizeof(ADJ_SCR_PRIM_POLY3), 16);
    memset(pWork->pPoly, 0, pWork->poly_num * sizeof(ADJ_SCR_PRIM_POLY3));
    prim_id = 0;
    pPoly3_last = 0;
    for (i = 0; i < pWork->poly_num; i++) {
        pPoly3->pPrev = pPoly3_last;
        pPoly3->pNext = 0;
        pPoly3->id = prim_id++;
        pPoly3->m0a = 0;
        pPoly3->m10 = pPoly_src->m0;
        pPoly3->m1c = 0;
        pPoly3->m14 = pPoly_src->m4;
        pPoly3->m20 = 0;
        pPoly3->m18 = pPoly_src->m8;
        pPoly3->m24 = 0;
        pPoly3->m28 = pPoly_src->m10;
        pPoly3->m0c = 0;
        for (k = 0; k < 3; k++) {
            gmin[k] = 3.4028235e38f;
            gmax[k] = -3.4028235e38f;
        }
        for (j = 0; j < 3; j++) {
            float *pV = pVertex[pPoly_src->vtx[j]];
            pPoly3->vtx[j][0] = pV[0];
            pPoly3->vtx[j][1] = pV[1];
            pPoly3->vtx[j][2] = pV[2];
            pPoly3->vtx[j][3] = 1.0f;
            for (k = 0; k < 3; k++) {
                if (gmin[k] > pPoly3->vtx[j][k]) gmin[k] = pPoly3->vtx[j][k];
                if (gmax[k] < pPoly3->vtx[j][k]) gmax[k] = pPoly3->vtx[j][k];
            }
        }
        sceVu0SubVector(vv[0], pPoly3->vtx[1], pPoly3->vtx[0]);
        sceVu0SubVector(vv[1], pPoly3->vtx[2], pPoly3->vtx[1]);
        sceVu0OuterProduct(pPoly3->nor, vv[0], vv[1]);
        sceVu0Normalize(pPoly3->nor, pPoly3->nor);
        Adj_scr_ex_grid_bit_get(this, gmin, gmax, &pPoly3->m1c);
        if (pPoly3_last) pPoly3_last->pNext = pPoly3;
        pPoly3_last = pPoly3;
        pPoly3++;
        pPoly_src++;
    }
    work_grid_list_create(pWork, 0, div_num0);
    work_grid_list_create(pWork, 1, div_num1);
    return pWork;
}

#endif
