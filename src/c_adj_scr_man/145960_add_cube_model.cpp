// Recovered from c_adj_scr_man.cpp: add_cube_model at 0x145960, 1068 bytes.
// Box collision model: 12 triangles, no-adjust faces, wall test at 45 degrees.

// Recovered from c_adj_scr_man.cpp: classADJ_SCR_MAN::add_cube_model at 0x145960, 1068 bytes.
// Adds a box collision model: allocates 12 triangles, builds the 8 corners
// from rad0/rad1 (min/max per axis) through mat, then for each triangle
// copies its corners, takes its bounding box for the two grid bitmaps,
// computes its unit normal and attributes, marks it no-adjust when its
// face is flagged in noadj_flag, and marks it as a wall when it is steeper
// than 45 degrees. Returns the triangle array (0 when allocation fails).

#ifndef RECOVERED_ADD_CUBE_MODEL_CPP
#define RECOVERED_ADD_CUBE_MODEL_CPP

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
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle, float (*mat)[4], float *rad0, float *rad1, int type, int noadj_flag);
    int add_poly3_prims(ADJ_SCR_PRIM_HANDLE *pHandle, classWORK_CORE *pParent, ADJ_SCR_PRIM_POLY3 *pPrim, int num);
};

extern unsigned char DAT_004bd6c0[];
extern signed char DAT_00428da0[12][3];
extern sceVu0FVECTOR DAT_00428dd0;
extern signed char DAT_004b0aa8[] __attribute__((section(".sdata")));

extern "C" {
void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1);
void sceVu0SubVector(float *v0, float *v1, float *v2);
void sceVu0OuterProduct(float *v0, float *v1, float *v2);
void sceVu0Normalize(float *v0, float *v1);
float sceVu0InnerProduct(float *v0, float *v1);
void *memset(void *, int, unsigned int);
float FUN_0011f410(float);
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

unsigned int *classADJ_SCR_MAN::add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle, float (*mat)[4], float *rad0, float *rad1, int type, int noadj_flag)
{
    sceVu0FVECTOR v[8];
    sceVu0FVECTOR r[2];
    sceVu0FVECTOR v_norm = { 0.0f, 1.0f, 0.0f, 1.0f };
    ADJ_SCR_PRIM_POLY3 *pPrim;
    int z;
    int x;
    int y;
    int n;

    pHandle->pPrim = (ADJ_SCR_PRIM_POLY3 *)malloc((classHEAP *)DAT_004bd6c0, 1344, 16);
    if (!pHandle->pPrim) return 0;
    memset(pHandle->pPrim, 0, 1344);
    sceVu0CopyVector(r[0], rad0);
    sceVu0CopyVector(r[1], rad1);
    for (x = 0; x < 2; x++) {
        for (y = 0; y < 2; y++) {
            for (z = 0; z < 2; z++) {
                n = x * 4 + y * 2 + z;
                v[n][0] = r[z][0];
                v[n][1] = r[x][1];
                v[n][2] = r[y][2];
                v[n][3] = 1.0f;
                sceVu0ApplyMatrix(v[n], mat, v[n]);
            }
        }
    }
    pPrim = pHandle->pPrim;
    for (n = 0; n < 12; pPrim++, n++) {
        pPrim->mNext = 0;
        for (z = 0; z < 3; z++) {
            r[0][z] = 3.4028235e38f;
            r[1][z] = -3.4028235e38f;
        }
        for (z = 0; z < 3; z++) {
            Vu0CopyVectorMoveI(pPrim->mVertex[z], v[DAT_00428da0[n][z]]);
            if (r[0][0] > pPrim->mVertex[z][0]) r[0][0] = pPrim->mVertex[z][0];
            if (r[0][1] > pPrim->mVertex[z][1]) r[0][1] = pPrim->mVertex[z][1];
            if (r[0][2] > pPrim->mVertex[z][2]) r[0][2] = pPrim->mVertex[z][2];
            if (r[1][0] < pPrim->mVertex[z][0]) r[1][0] = pPrim->mVertex[z][0];
            if (r[1][1] < pPrim->mVertex[z][1]) r[1][1] = pPrim->mVertex[z][1];
            if (r[1][2] < pPrim->mVertex[z][2]) r[1][2] = pPrim->mVertex[z][2];
        }
        Poly3_normal(pPrim);
        Adj_scr_grid_bit_get(this, r[0], r[1], mGrid0_size, mGrid0_base, pPrim->mGrid0);
        Adj_scr_grid_bit_get(this, r[0], r[1], mGrid1_size, mGrid1_base, pPrim->mGrid1);
        pPrim->mFlag = 0;
        pPrim->mpParent = pParent;
        add_poly_attr_set(pPrim, type);
        if (noadj_flag & DAT_004b0aa8[n >> 1]) pPrim->mFlag |= 0x80;
        if (sceVu0InnerProduct(v_norm, pPrim->mNormal) < FUN_0011f410(0.7853982f)) pPrim->mFlag |= 1;
    }
    add_poly3_prims(pHandle, pParent, pHandle->pPrim, 12);
    return (unsigned int *)pHandle->pPrim;
}

#endif
