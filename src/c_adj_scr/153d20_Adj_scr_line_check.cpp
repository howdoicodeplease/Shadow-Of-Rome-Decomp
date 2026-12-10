// Recovered from c_adj_scr.cpp: Adj_scr_line_check at 0x153d20, 2024 bytes.
// Adj_scr_line_check: pos0/pos1 declared as sceVu0FVECTOR params (16-byte stack homes), pIdx = base + z*div + x

#ifndef RECOVERED_ADJ_SCR_LINE_CHECK_CPP
#define RECOVERED_ADJ_SCR_LINE_CHECK_CPP

// Adj_scr_line_check at 0x153d20, 2024 bytes (c_adj_scr.cpp).
// Finds the wall polygons the segment pos0-pos1 crosses. Clamps the segment's
// XZ bounding box to the manager grid, counts the candidate polygons of every
// model in the covered cells (opt_flag & 3 picks which part of each cell's
// list), then tests each unchecked polygon in the cells the segment touches.
// Returns the touch flags of the first hit (or of the nearest one with
// opt_flag 0x100) and copies the hit point and normal out.

#include "include/vu0.h"

extern "C" float cosf(float);

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char pad00[12];
    unsigned int check_cnt;     // +0x0c
    unsigned char pad10[24];
    unsigned int attr;          // +0x28
    unsigned char pad2c[4];
    sceVu0FVECTOR normal;       // +0x30
    sceVu0FVECTOR vtx[3];       // +0x40
};
struct ADJ_SCR_GRID_INDEX {
    unsigned short *pList;      // +0x00
    int all_num;                // +0x04
    int start;                  // +0x08
    int num;                    // +0x0c
    int check_num;              // +0x10
    unsigned short *pCheck;     // +0x14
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
    sceVu0FVECTOR limit;        // +0x10
    sceVu0FVECTOR size;         // +0x20
    sceVu0FVECTOR pad30;
    short div;                  // +0x40
    short pad42[7];
    int flat;                   // +0x50
    float floor;                // +0x54
    ADJ_SCR_MODEL_WORK *pModel; // +0x58
    int model_valid_check();
};

int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN *);
void Adj_scr_man_check_cnt_add(classADJ_SCR_MAN *, int);
int line_grid_touch_check(float *pos0, float *pos1, float *grid_pos, float *grid_size);
int line_touch_check(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos0, float *pos1, float *point);
float Vu0_distance(float *v0, float *v1);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int Adj_scr_line_check(classADJ_SCR_MAN *pManager, unsigned int opt_flag, sceVu0FVECTOR pos0, sceVu0FVECTOR pos1,
                       float (*pIs_pos)[4], float (*pIs_normal)[4])
{
    ADJ_SCR_MODEL_WORK *pModel_work;
    ADJ_SCR_PRIM_POLY3 *pCkprim;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_GRID_INDEX *pIdx;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR gmax;
    sceVu0FVECTOR point;
    sceVu0FVECTOR gpos;
    sceVu0FVECTOR move_vec;
    float dx;
    float dz;
    float exrad;
    float exrad_y;
    float ftmp;
    int x0;
    int z0;
    int i;
    int check_cnt;
    int div_num;
    int from_x;
    int to_x;
    int from_z;
    int to_z;
    int poly_num;
    unsigned int attr;
    unsigned short *pList;
    float near_dis;
    float thang0;
    int is_flag;
    float yy0;
    float yy1;

    near_dis = 3.4028235e38f;
    thang0 = cosf(0.7853982f);
    is_flag = 0;
    if (!pManager) return 0;
    if (!pManager->model_valid_check()) return 0;
    sceVu0SubVector(move_vec, pos0, pos1);
    div_num = pManager->div;
    for (i = 0; i < 3; i += 2) {
        if (pos0[i] < pos1[i]) {
            gmin[i] = pos0[i];
            gmax[i] = pos1[i];
        } else {
            gmin[i] = pos1[i];
            gmax[i] = pos0[i];
        }
        if (gmin[i] < pManager->origin[i]) gmin[i] = pManager->origin[i];
        if (!(gmax[i] <= pManager->limit[i])) gmax[i] = pManager->limit[i];
    }
    from_x = (int)((gmin[0] - pManager->origin[0]) / pManager->size[0]);
    to_x = (int)((gmax[0] - pManager->origin[0]) / pManager->size[0]);
    from_z = (int)((gmin[2] - pManager->origin[2]) / pManager->size[2]);
    to_z = (int)((gmax[2] - pManager->origin[2]) / pManager->size[2]);
    if (to_x >= div_num) to_x = div_num - 1;
    if (to_z >= div_num) to_z = div_num - 1;
    pModel_work = pManager->pModel;
    poly_num = 0;
    while (pModel_work) {
        for (x0 = from_x; x0 <= to_x; x0++) {
            for (z0 = from_z; z0 <= to_z; z0++) {
                if (!pModel_work->pIdx) continue;
                pIdx = pModel_work->pIdx + z0 * div_num + x0;
                pIdx->check_num = 0;
                pIdx->pCheck = 0;
                switch (opt_flag & 3) {
                case 1:
                    pIdx->pCheck = pIdx->pList;
                    pIdx->check_num = pIdx->start;
                    break;
                case 2:
                    pIdx->pCheck = pIdx->pList + pIdx->start;
                    pIdx->check_num = pIdx->num;
                    break;
                case 3:
                    pIdx->pCheck = pIdx->pList;
                    pIdx->check_num = pIdx->all_num;
                    break;
                }
                poly_num += pIdx->check_num;
            }
        }
        pModel_work = pModel_work->pNext;
    }
    if (!poly_num) return 0;
    dx = ABS(gmax[0] - gmin[0]);
    dz = ABS(gmax[2] - gmin[2]);
    if (dx > dz) {
        exrad = dx;
    } else {
        exrad = dz;
    }
    exrad_y = ABS(gmax[1] - gmin[1]);
    pModel_work = pManager->pModel;
    while (pModel_work) {
        pPoly3 = pModel_work->pPoly3;
        check_cnt = Adj_scr_man_check_cnt_get(pManager);
        gpos[0] = pManager->origin[0] + pManager->size[0] * (float)from_x;
        for (x0 = from_x; x0 <= to_x; x0++, gpos[0] += pManager->size[0]) {
            gpos[2] = pManager->origin[2] + pManager->size[2] * (float)from_z;
            for (z0 = from_z; z0 <= to_z; z0++, gpos[2] += pManager->size[2]) {
                if (!pModel_work->pIdx) continue;
                pIdx = pModel_work->pIdx + z0 * div_num + x0;
                pList = pIdx->pCheck;
                poly_num = pIdx->check_num;
                if (!poly_num) continue;
                if (!pList) continue;
                if (!line_grid_touch_check(pos0, pos1, gpos, pManager->size)) continue;
                for (i = 0; i < poly_num; i++, pList++) {
                    pCkprim = &pPoly3[*pList];
                    if (pCkprim->check_cnt >= check_cnt) continue;
                    pCkprim->check_cnt = check_cnt;
                    attr = pCkprim->attr;
                    if (opt_flag & 8) {
                        if (attr & 2) continue;
                    }
                    if (opt_flag & 0x10) {
                        if (!(attr & 0x800)) continue;
                    }
                    if (attr & 0x2000) continue;
                    if (opt_flag & 4) {
                        if (!(sceVu0InnerProduct(pCkprim->normal, move_vec) <= thang0)) continue;
                    }
                    yy0 = pos0[1];
                    yy1 = pos1[1];
                    if (yy0 < pCkprim->vtx[0][1] && yy0 < pCkprim->vtx[1][1] && yy0 < pCkprim->vtx[2][1] &&
                        yy1 < pCkprim->vtx[0][1] && yy1 < pCkprim->vtx[1][1] && yy1 < pCkprim->vtx[2][1]) continue;
                    if (!(yy0 <= pCkprim->vtx[0][1]) && !(yy0 <= pCkprim->vtx[1][1]) && !(yy0 <= pCkprim->vtx[2][1]) &&
                        !(yy1 <= pCkprim->vtx[0][1]) && !(yy1 <= pCkprim->vtx[1][1]) && !(yy1 <= pCkprim->vtx[2][1])) continue;
                    if (!line_touch_check(pCkprim, pos0, pos1, point)) continue;
                    if (opt_flag & 0x100) {
                        ftmp = Vu0_distance(point, pos1);
                        if (!(ftmp <= near_dis)) continue;
                        near_dis = ftmp;
                    }
                    if (pIs_pos) sceVu0CopyVector(*pIs_pos, point);
                    if (pIs_normal) Vu0CopyVectorMoveW(*pIs_normal, pCkprim->normal);
                    if (!(attr & 1)) {
                        if (attr & 4) {
                            is_flag |= 4;
                        } else {
                            is_flag |= 2;
                        }
                    } else {
                        is_flag |= 1;
                    }
                    if (attr & 2) is_flag |= 8;
                    if (attr & 0x800) is_flag |= 0x20;
                    if (attr & 8) is_flag |= 0x80;
                    if (!(opt_flag & 0x100)) {
                        Adj_scr_man_check_cnt_add(pManager, 1);
                        return is_flag;
                    }
                }
            }
        }
        pModel_work = pModel_work->pNext;
    }
    Adj_scr_man_check_cnt_add(pManager, 1);
    return is_flag;
}

#endif
