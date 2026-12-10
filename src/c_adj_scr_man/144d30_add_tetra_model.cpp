// Recovered from c_adj_scr_man.cpp: add_tetra_model at 0x144d30, 1364 bytes.
// Pyramid collision model: 4 or 6 triangles, apex height from the base when negative.

// Recovered from c_adj_scr_man.cpp: classADJ_SCR_MAN::add_tetra_model at 0x144d30, 1364 bytes.
// Adds a box collision model: allocates 12 triangles, builds the 8 corners
// from rad0/rad1 (min/max per axis) through mat, then for each triangle
// copies its corners, takes its bounding box for the two grid bitmaps,
// computes its unit normal and attributes, marks it no-adjust when its
// face is flagged in noadj_flag, and marks it as a wall when it is steeper
// than 45 degrees. Returns the triangle array (0 when allocation fails).

#ifndef RECOVERED_ADD_TETRA_MODEL_CPP
#define RECOVERED_ADD_TETRA_MODEL_CPP

#include "include/vu0.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

class classHEAP;
class classWORK_CORE;

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0xc];
    int mNext;                         // +0x0c
    unsigned int mGrid0[3];            // +0x10
    unsigned int mGrid1[3];            // +0x1c
    unsigned int mFlag;                // +0x28
    classWORK_CORE *mpParent;          // +0x2c
    sceVu0FVECTOR mNormal;             // +0x30
    sceVu0FVECTOR mVertex[3];          // +0x40
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[4];
    ADJ_SCR_PRIM_POLY3 *pPrim;         // +0x04
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x20];
    float mGrid0_base[4];              // +0x20
    float mGrid1_base[4];              // +0x30
    short mGrid0_size;                 // +0x40
    short mGrid1_size;                 // +0x42
    unsigned int *add_tetra_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle, float (*mat)[4], float *rad0, float *rad1, int type, int no_bottom);
    int add_poly3_prims(ADJ_SCR_PRIM_HANDLE *pHandle, classWORK_CORE *pParent, ADJ_SCR_PRIM_POLY3 *pPrim, int num);
};

extern unsigned char DAT_004bd6c0[];
extern signed char DAT_00428e10[6][3];
extern sceVu0FVECTOR DAT_00428e30;

extern "C" {
void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1);
void sceVu0SubVector(float *v0, float *v1, float *v2);
void sceVu0OuterProduct(float *v0, float *v1, float *v2);
void sceVu0Normalize(float *v0, float *v1);
float sceVu0InnerProduct(float *v0, float *v1);
void *memset(void *, int, unsigned int);
float FUN_0011f410(float);
float FUN_0011f798(float);
}
void add_poly_attr_set(ADJ_SCR_PRIM_POLY3 *pPrim, int type);
unsigned int *malloc(classHEAP *pHeap, unsigned int size, int align);
void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pMan, float *min, float *max, int size, float *base, unsigned int *bit);

static inline void Poly3_normal(ADJ_SCR_PRIM_POLY3 *pPrim)
{
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v0;

    sceVu0SubVector(v0, pPrim->mVertex[1], pPrim->mVertex[0]);
    sceVu0SubVector(v1, pPrim->mVertex[2], pPrim->mVertex[1]);
    sceVu0OuterProduct(pPrim->mNormal, v0, v1);
    sceVu0Normalize(pPrim->mNormal, pPrim->mNormal);
}

#define ABS(a) ((a) < 0.0f ? -(a) : (a))

unsigned int *classADJ_SCR_MAN::add_tetra_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle, float (*mat)[4], float *rad0, float *rad1, int type, int no_bottom)
{
    sceVu0FVECTOR v[5];
    sceVu0FVECTOR r[2];
    sceVu0FVECTOR v_norm = { 0.0f, 1.0f, 0.0f, 1.0f };
    ADJ_SCR_PRIM_POLY3 *pPrim;
    int x;
    int z;
    int n;
    float height;
    float rr;
    int poly_num;

    poly_num = 6;
    if (no_bottom) poly_num = 4;
    pHandle->pPrim = (ADJ_SCR_PRIM_POLY3 *)malloc((classHEAP *)DAT_004bd6c0, poly_num * sizeof(ADJ_SCR_PRIM_POLY3), 16);
    if (!pHandle->pPrim) return 0;
    memset(pHandle->pPrim, 0, poly_num * sizeof(ADJ_SCR_PRIM_POLY3));
    sceVu0CopyVector(r[0], rad0);
    sceVu0CopyVector(r[1], rad1);
    for (z = 0; z < 2; z++) {
        for (x = 0; x < 2; x++) {
            n = z * 2 + x;
            v[n][0] = r[x][0];
            v[n][1] = 0.0f;
            v[n][2] = r[z][2];
            v[n][3] = 1.0f;
            sceVu0ApplyMatrix(v[n], mat, v[n]);
        }
    }
    height = rad0[1];
    if (height < 0.0f) {
        rr = ABS(rad0[0]);
        if (rr < ABS(rad0[2])) rr = ABS(rad0[2]);
        if (rr < ABS(rad1[0])) rr = ABS(rad1[0]);
        if (rr < ABS(rad1[2])) rr = ABS(rad1[2]);
        height = rr * FUN_0011f798(1.0471976f);
    }
    v[4][1] = height;
    v[4][3] = 1.0f;
    v[4][0] = 0.0f;
    v[4][2] = 0.0f;
    sceVu0ApplyMatrix(v[4], mat, v[4]);
    pPrim = pHandle->pPrim;
    for (n = 0; n < poly_num; pPrim++, n++) {
        pPrim->mNext = 0;
        for (x = 0; x < 3; x++) {
            r[0][x] = 3.4028235e38f;
            r[1][x] = -3.4028235e38f;
        }
        for (x = 0; x < 3; x++) {
            Vu0CopyVectorMoveI(pPrim->mVertex[x], v[DAT_00428e10[n][x]]);
            if (r[0][0] > pPrim->mVertex[x][0]) r[0][0] = pPrim->mVertex[x][0];
            if (r[0][1] > pPrim->mVertex[x][1]) r[0][1] = pPrim->mVertex[x][1];
            if (r[0][2] > pPrim->mVertex[x][2]) r[0][2] = pPrim->mVertex[x][2];
            if (r[1][0] < pPrim->mVertex[x][0]) r[1][0] = pPrim->mVertex[x][0];
            if (r[1][1] < pPrim->mVertex[x][1]) r[1][1] = pPrim->mVertex[x][1];
            if (r[1][2] < pPrim->mVertex[x][2]) r[1][2] = pPrim->mVertex[x][2];
        }
        Poly3_normal(pPrim);
        Adj_scr_grid_bit_get(this, r[0], r[1], mGrid0_size, mGrid0_base, pPrim->mGrid0);
        Adj_scr_grid_bit_get(this, r[0], r[1], mGrid1_size, mGrid1_base, pPrim->mGrid1);
        pPrim->mFlag = 0;
        pPrim->mpParent = pParent;
        add_poly_attr_set(pPrim, type);
        if (sceVu0InnerProduct(v_norm, pPrim->mNormal) < FUN_0011f410(0.7853982f)) pPrim->mFlag |= 1;
    }
    add_poly3_prims(pHandle, pParent, pHandle->pPrim, poly_num);
    return (unsigned int *)pHandle->pPrim;
}

#endif
