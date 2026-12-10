// Recovered from c_adj_scr.cpp: wall_adj at 0x1548d0, 1540 bytes.
// classADJ_SCR_LINE::wall_adj: attr chain with the &1 test inverted, ckrad = ABS(dx) + ABS(dz) in one expression, dis *= 2 before the Vu0CopyVectorMove

#ifndef RECOVERED_WALL_ADJ_CPP
#define RECOVERED_WALL_ADJ_CPP

// classADJ_SCR_LINE::wall_adj at 0x1548d0, 1540 bytes.
// Pushes a line segment (mpPoint0..mpPoint1 plus the owner-rotated offset)
// out of the walls it crosses, up to 17 passes, and returns the touch info.

#include "include/vu0.h"

extern "C" float cosf(float);
float Fpu_distance(float *v0, float *v1);
float Vu0_distance(float *v0, float *v1);

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x28];
    unsigned int mFlag;                // +0x28
    void *mpParent;                    // +0x2c
    sceVu0FVECTOR mNormal;             // +0x30
    sceVu0FVECTOR mVertex[3];          // +0x40
};

struct ADJ_SCR_PRIM_EXCEPT_INFO {
    float mRad;                        // +0x00
    float mY_low;                      // +0x04
    float mY_high;                     // +0x08
    unsigned int mAttr;                // +0x0c
    unsigned int mFlag;                // +0x10
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x20];
    float mGrid0_base[4];              // +0x20
    float mGrid1_base[4];              // +0x30
    short mGrid0_size;                 // +0x40
    short mGrid1_size;                 // +0x42
    int model_valid_check(void);
};

struct ADJ_SCR_OWNER {
    unsigned char _pad_0;
    unsigned char mType;               // +0x01
    unsigned char _pad_2[0xb2 - 2];
    short mAng_y;                      // +0xb2
};

class classADJ_SCR {
public:
    unsigned int gate_key_calc(void);
    void pick_up_wall_prim(float *pos, float *move_vec, ADJ_SCR_PRIM_EXCEPT_INFO *pExcept, unsigned int *pGrid_bit, int *pNum);
};

class classADJ_SCR_LINE {
public:
    classADJ_SCR_MAN *mpManager;       // +0x00
    ADJ_SCR_OWNER *mpParent;           // +0x04
    float *mpPoint0;                   // +0x08
    float *mpPoint1;                   // +0x0c
    unsigned char _pad_10[0x50 - 0x10];
    sceVu0FVECTOR mOfs;                // +0x50
    unsigned char _pad_60[0x10];
    sceVu0FVECTOR mPos0;               // +0x70
    sceVu0FVECTOR mPos1;               // +0x80
    float mLength;                     // +0x90
    int wall_adj(float *adj_normal, int opt_flag);
};

extern ADJ_SCR_PRIM_POLY3 *DAT_004e4880[];
extern ADJ_SCR_PRIM_POLY3 *DAT_004e5880[];

void Vu0_make_matrix_Y(float (*m)[4], short ang);
void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pMan, float *min, float *max, int size, float *base, unsigned int *bit);
int line_touch_check(ADJ_SCR_PRIM_POLY3 *pPrim, float *p0, float *p1, float *point);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int classADJ_SCR_LINE::wall_adj(float *adj_normal, int opt_flag)
{
    ADJ_SCR_PRIM_EXCEPT_INFO except;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_PRIM_POLY3 *pAdj_last;
    ADJ_SCR_PRIM_POLY3 **seqp1;
    ADJ_SCR_PRIM_POLY3 **seqp2;
    unsigned int model_grid_bit[3];
    unsigned int model_grid_bit_old[3];
    sceVu0FVECTOR line_offset;
    sceVu0FVECTOR point;
    sceVu0FVECTOR loop_old_pos;
    sceVu0FVECTOR movvec;
    sceVu0FVECTOR offset;
    int info;
    int loop;
    int loop_x;
    int check_num[2];
    float dis;
    float ckrad;
    float thang;
    unsigned int gate_key;
    int attr;
    int is_flag;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR gmax;
    ADJ_SCR_OWNER *pOwner;

    info = 0;
    if (!mpManager) return 0;
    if (!mpManager->model_valid_check()) return 0;
    except.mAttr = ((classADJ_SCR *)this)->gate_key_calc();
    except.mFlag = opt_flag;
    pOwner = mpParent;
    sceVu0CopyVector(line_offset, mOfs);
    if (pOwner) {
        switch (pOwner->mType) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 8: {
            sceVu0FMATRIX mat;
            Vu0_make_matrix_Y(mat, pOwner->mAng_y);
            sceVu0ApplyMatrix(line_offset, mat, mOfs);
            break;
        }
        }
    }
    sceVu0AddVector(mPos0, mpPoint0, line_offset);
    sceVu0AddVector(mPos1, mpPoint1, line_offset);
    mLength = Vu0_distance(mPos0, mPos1);
    if (mLength == 0.0f) return 0;
    sceVu0SubVector(movvec, mpPoint0, mpPoint1);
    sceVu0Normalize(movvec, movvec);
    sceVu0CopyVector(loop_old_pos, mpPoint1);
    loop = 16;
    pAdj_last = 0;
    thang = cosf(2.3561945f);
    do {
        model_grid_bit_old[0] = model_grid_bit[0];
        model_grid_bit_old[1] = model_grid_bit[1];
        model_grid_bit_old[2] = model_grid_bit[2];
        dis = Fpu_distance(mPos0, loop_old_pos);
        if (dis < mLength) dis = mLength;
        dis *= 2.0f;
        Vu0CopyVectorMove(loop_old_pos, mPos0);
        gmin[0] = MIN(mPos0[0], mPos1[0]);
        gmin[1] = MIN(mPos0[1], mPos1[1]);
        gmin[2] = MIN(mPos0[2], mPos1[2]);
        gmax[0] = MAX(mPos0[0], mPos1[0]);
        gmax[1] = MAX(mPos0[1], mPos1[1]);
        gmax[2] = MAX(mPos0[2], mPos1[2]);
        Adj_scr_grid_bit_get(mpManager, gmin, gmax, mpManager->mGrid0_size, mpManager->mGrid0_base, model_grid_bit);
        if (model_grid_bit_old[0] != model_grid_bit[0] || model_grid_bit_old[2] != model_grid_bit[2]) {
            except.mRad = 5.0f + dis;
            except.mY_low = except.mRad;
            except.mY_high = -except.mRad;
            ((classADJ_SCR *)this)->pick_up_wall_prim(mPos0, movvec, &except, model_grid_bit, check_num);
        }
        loop_x = check_num[0];
        seqp1 = DAT_004e4880;
        while (loop_x--) {
            pPoly3 = *seqp1++;
            if (pPoly3 == pAdj_last) continue;
            if (!line_touch_check(pPoly3, mPos0, mPos1, point)) continue;
            if (!(pPoly3->mFlag & 1)) {
                if (pPoly3->mFlag & 4) {
                    attr = 4;
                } else {
                    attr = 2;
                }
            } else {
                attr = 1;
            }
            info |= 0x80000000 | attr;
            sceVu0SubVector(offset, point, mPos0);
            {
                sceVu0FVECTOR vec;
                sceVu0Normalize(vec, offset);
                sceVu0ScaleVector(vec, vec, 2.0f);
                sceVu0AddVector(offset, offset, vec);
            }
            sceVu0AddVector(mPos0, mPos0, offset);
            sceVu0AddVector(mPos1, mPos1, offset);
            Vu0CopyVectorMove(adj_normal, pPoly3->mNormal);
            pAdj_last = pPoly3;
        }
        loop_x = check_num[1];
        seqp2 = DAT_004e5880;
        while (loop_x--) {
            pPoly3 = *seqp2++;
            if (pPoly3 == pAdj_last) continue;
            if (!line_touch_check(pPoly3, mPos0, mPos1, point)) continue;
            if (!(pPoly3->mFlag & 1)) {
                if (pPoly3->mFlag & 4) {
                    attr = 4;
                } else {
                    attr = 2;
                }
            } else {
                attr = 1;
            }
            info |= 0x80000000 | attr;
            sceVu0SubVector(offset, point, mPos0);
            {
                sceVu0FVECTOR vec;
                sceVu0Normalize(vec, offset);
                sceVu0ScaleVector(vec, vec, 2.0f);
                sceVu0AddVector(offset, offset, vec);
            }
            sceVu0AddVector(mPos0, mPos0, offset);
            sceVu0AddVector(mPos1, mPos1, offset);
            Vu0CopyVectorMove(adj_normal, pPoly3->mNormal);
            pAdj_last = pPoly3;
        }
        ckrad = ABS(mPos0[0] - loop_old_pos[0]) + ABS(mPos0[2] - loop_old_pos[2]);
        if (0.0f == ckrad) break;
    } while (loop--);
    sceVu0SubVector(mpPoint0, mPos0, line_offset);
    sceVu0SubVector(mpPoint1, mPos1, line_offset);
    return info;
}

#endif
