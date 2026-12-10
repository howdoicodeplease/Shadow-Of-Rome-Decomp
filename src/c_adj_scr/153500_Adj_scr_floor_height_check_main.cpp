// Recovered from c_adj_scr.cpp: Adj_scr_floor_height_check_main at 0x153500, 1248 bytes.
// Floor height check over the grid cell of pos0: segment pos0-pos1 against each floor polygon, keeping the highest hit. Inside test takes the vertex array as a parameter.

#ifndef RECOVERED_ADJ_SCR_FLOOR_HEIGHT_CHECK_MAIN_CPP
#define RECOVERED_ADJ_SCR_FLOOR_HEIGHT_CHECK_MAIN_CPP

#include "include/vu0.h"

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char pad00[40];
    unsigned int attr;          // +0x28
    unsigned char pad2c[4];
    sceVu0FVECTOR normal;       // +0x30
    sceVu0FVECTOR vtx[3];       // +0x40
};
struct ADJ_SCR_GRID_INDEX {
    unsigned short *pList;      // +0x00
    int pad04;
    int start;                  // +0x08
    int num;                    // +0x0c
    int pad10[2];
};
struct ADJ_SCR_MODEL_WORK {
    int pad00[2];
    ADJ_SCR_PRIM_POLY3 *pPoly3; // +0x08
    ADJ_SCR_GRID_INDEX *pIdx;   // +0x0c
    int pad10[2];
    ADJ_SCR_MODEL_WORK *pNext;  // +0x18
};
class classADJ_SCR_MAN {
public:
    sceVu0FVECTOR origin;       // +0x00
    sceVu0FVECTOR pad10;
    sceVu0FVECTOR size;         // +0x20
    sceVu0FVECTOR pad30;
    short div;                  // +0x40
    short pad42[7];
    int flat;                   // +0x50
    float floor;                // +0x54
    ADJ_SCR_MODEL_WORK *pModel; // +0x58
    int model_valid_check();
};

extern unsigned char adj_scr_next_vtx[3] __attribute__((section(".sdata")));

int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN *);
int poly_far_check_1(ADJ_SCR_PRIM_POLY3 *, float *, float);

static inline float plane_dist(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos)
{
    sceVu0FVECTOR tmp;
    float d;
    sceVu0MulVector(tmp, pPrim->normal, pPrim->vtx[0]);
    d = -(tmp[0] + tmp[1] + tmp[2]);
    sceVu0MulVector(tmp, pPrim->normal, pos);
    return d + (tmp[0] + tmp[1] + tmp[2]);
}

static inline int poly_cross(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos0, float *pos1, float *out)
{
    float d0 = plane_dist(pPrim, pos0);
    float d1 = plane_dist(pPrim, pos1);
    if (d0 * d1 < 0.0f) {
        d0 = (d0 < 0.0f) ? -d0 : d0;
        d1 = (d1 < 0.0f) ? -d1 : d1;
        sceVu0InterVector(out, pos0, pos1, d1 / (d0 + d1));
        return 1;
    }
    return 0;
}

static inline int poly_inside(float (*vtx)[4], float *normal, float *pos)
{
    sceVu0FVECTOR c;
    sceVu0FVECTOR f;
    sceVu0FVECTOR e;
    unsigned int k;
    k = 0;
    while (k < 3) {
        sceVu0SubVector(e, vtx[adj_scr_next_vtx[k]], vtx[k]);
        sceVu0SubVector(f, pos, vtx[k]);
        sceVu0OuterProduct(c, e, f);
        sceVu0Normalize(c, c);
        if (sceVu0InnerProduct(c, normal) < 0.0f) {
            return 0;
        }
        k++;
    }
    return 1;
}

int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *pManager, float *pos0, float *pos1,
                                    float (*pIs_pos)[4], float (*pIs_normal)[4])
{
    ADJ_SCR_MODEL_WORK *pModel_work;
    sceVu0FVECTOR hpos;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR hnorm;
    ADJ_SCR_GRID_INDEX *pIdx;
    unsigned int is_flag;
    ADJ_SCR_PRIM_POLY3 *pCkprim;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    int x0;
    int z0;
    int i;
    int div_num;
    unsigned short *pList;
    int check_cnt;

    is_flag = 0;
    if (!pManager) {
        return 0;
    }
    if (pManager->flat) {
        if (pIs_pos) {
            sceVu0CopyVector(*pIs_pos, pos0);
            (*pIs_pos)[1] = pManager->floor;
        }
        if (pIs_normal) {
            (*pIs_normal)[0] = 0.0f;
            (*pIs_normal)[1] = 1.0f;
            (*pIs_normal)[2] = 0.0f;
            (*pIs_normal)[3] = 1.0f;
        }
        return 1;
    }
    if (!pManager->model_valid_check()) {
        return 0;
    }
    check_cnt = Adj_scr_man_check_cnt_get(pManager);
    sceVu0CopyVector(hpos, pos1);
    x0 = (int)((pos0[0] - pManager->origin[0]) / pManager->size[0]);
    if (x0 < 0 || x0 >= pManager->div) {
        return 0;
    }
    z0 = (int)((pos0[2] - pManager->origin[2]) / pManager->size[2]);
    if (z0 < 0 || z0 >= pManager->div) {
        return 0;
    }
    pModel_work = pManager->pModel;
    while (pModel_work) {
        pPoly3 = pModel_work->pPoly3;
        div_num = pManager->div;
        if (!pModel_work->pIdx) {
            continue;
        }
        pIdx = pModel_work->pIdx + z0 * div_num + x0;
        pList = pIdx->pList + pIdx->start;
        for (i = 0; i < pIdx->num; i++, pList++) {
            pCkprim = &pPoly3[*pList];
            if (pCkprim->attr & 0x2080) {
                continue;
            }
            if (!poly_far_check_1(pCkprim, pos0, 5.0f)) {
                continue;
            }
            if (!poly_cross(pCkprim, pos0, pos1, tpos)) {
                continue;
            }
            if (!poly_inside(pCkprim->vtx, pCkprim->normal, tpos)) {
                continue;
            }
            if (tpos[1] <= hpos[1]) {
                continue;
            }
            Vu0CopyVectorMoveW(hpos, tpos);
            Vu0CopyVectorMoveW(hnorm, pCkprim->normal);
            is_flag = 1;
            if (pCkprim->attr & 8) {
                is_flag |= 0x80;
            }
        }
        pModel_work = pModel_work->pNext;
    }
    if (is_flag) {
        if (pIs_pos) {
            sceVu0CopyVector(*pIs_pos, hpos);
        }
        if (pIs_normal) {
            sceVu0CopyVector(*pIs_normal, hnorm);
        }
    }
    return is_flag;
}

#endif
