// Recovered from c_adj_scr.cpp: pick_up_wall_prim at 0x157f70, 1016 bytes.
// pick_up_wall_prim: pos/move_vec declared as sceVu0FVECTOR params, which gives them the 16-byte stack homes retail has

#ifndef RECOVERED_PICK_UP_WALL_PRIM_CPP
#define RECOVERED_PICK_UP_WALL_PRIM_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0xc];
    unsigned int mCheck;            // +0x0c
    unsigned char _pad_10[0x18];
    unsigned int mAttr;             // +0x28
    unsigned char _pad_2c[4];
    float mNor[4];                  // +0x30
    float mVtx[3][4];               // +0x40
};

struct ADJ_SCR_GRID_INDEX {
    unsigned short *pList;          // +0x00
    int num;                        // +0x04
    int num_a;                      // +0x08
    int num_b;                      // +0x0c
    unsigned char _pad_10[8];
};

struct ADJ_SCR_MODEL_WORK {
    unsigned char _pad_0[8];
    ADJ_SCR_PRIM_POLY3 *pPoly;      // +0x08
    ADJ_SCR_GRID_INDEX *pGrid[2];   // +0x0c
    unsigned char _pad_14[4];
    ADJ_SCR_MODEL_WORK *pNext;      // +0x18
};

struct ADJ_SCR_PRIM_EXCEPT_INFO {
    float mRad;                     // +0x00
    float mY_low;                   // +0x04
    float mY_high;                  // +0x08
    unsigned int mAttr;             // +0x0c
    unsigned int mFlag;             // +0x10
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x40];
    short mDiv_num;                 // +0x40
    unsigned char _pad_42[0x58 - 0x42];
    ADJ_SCR_MODEL_WORK *pTop;       // +0x58
};

class classADJ_SCR {
public:
    classADJ_SCR_MAN *mpMan;        // +0x00
    void pick_up_wall_prim(sceVu0FVECTOR pos, sceVu0FVECTOR move_vec, ADJ_SCR_PRIM_EXCEPT_INFO *pExcept, unsigned int *pGrid_bit, int *pNum);
};

extern ADJ_SCR_PRIM_POLY3 *DAT_004e4880[];
extern ADJ_SCR_PRIM_POLY3 *DAT_004e5880[];
extern "C" float FUN_0011f410(float);
int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN *pMan);
void Adj_scr_man_check_cnt_add(classADJ_SCR_MAN *pMan, int add);
int poly_far_check_1(ADJ_SCR_PRIM_POLY3 *pPoly, float *pos, float rad);
extern "C" float sceVu0InnerProduct(float *v0, float *v1);

static inline int poly_height_check(ADJ_SCR_PRIM_POLY3 *pPoly3, float *pos, float low, float high)
{
    float y0 = pos[1] + low;
    if (y0 < pPoly3->mVtx[0][1] && y0 < pPoly3->mVtx[1][1] && y0 < pPoly3->mVtx[2][1]) return 0;
    y0 = pos[1] + high;
    if (y0 > pPoly3->mVtx[0][1] && y0 > pPoly3->mVtx[1][1] && y0 > pPoly3->mVtx[2][1]) return 0;
    return 1;
}

void classADJ_SCR::pick_up_wall_prim(sceVu0FVECTOR pos, sceVu0FVECTOR move_vec, ADJ_SCR_PRIM_EXCEPT_INFO *pExcept, unsigned int *pGrid_bit, int *pNum)
{
    ADJ_SCR_MODEL_WORK *pModel_work;
    ADJ_SCR_PRIM_POLY3 *pCkprim;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_GRID_INDEX *pIdx;
    int check_num1;
    int check_num2;
    ADJ_SCR_PRIM_POLY3 **seqp1;
    ADJ_SCR_PRIM_POLY3 **seqp2;
    float ftmp;
    float thang0;
    float thang1;
    int x0;
    int z0;
    int i;
    int check_cnt;
    int div_num;
    unsigned short *pList;

    thang0 = FUN_0011f410(1.5707964f);
    thang1 = FUN_0011f410(2.3561945f);
    seqp1 = DAT_004e4880;
    seqp2 = DAT_004e5880;
    pModel_work = mpMan->pTop;
    check_num2 = 0;
    check_num1 = 0;
    div_num = mpMan->mDiv_num;
    check_cnt = Adj_scr_man_check_cnt_get(mpMan);
    for (; pModel_work; pModel_work = pModel_work->pNext) {
        pCkprim = pModel_work->pPoly;
        for (z0 = 0; z0 < div_num; z0++) {
            if (!(pGrid_bit[2] & (1 << z0))) continue;
            for (x0 = 0; x0 < div_num; x0++) {
                if (!(pGrid_bit[0] & (1 << x0))) continue;
                if (!pModel_work->pGrid[0]) continue;
                pIdx = pModel_work->pGrid[0] + z0 * div_num + x0;
                pList = pIdx->pList;
                for (i = 0; i < pIdx->num_a; i++, pList++) {
                    pPoly3 = &pCkprim[*pList];
                    if (pPoly3->mCheck >= check_cnt) continue;
                    pPoly3->mCheck = check_cnt;
                    if (pPoly3->mAttr & 0x80) continue;
                    if (pPoly3->mAttr & pExcept->mAttr) continue;
                    if (!poly_far_check_1(pPoly3, pos, pExcept->mRad)) continue;
                    if ((pExcept->mFlag & 0x20) && (pPoly3->mAttr & 4)) continue;
                    if (!poly_height_check(pPoly3, pos, pExcept->mY_low, pExcept->mY_high)) continue;
                    ftmp = sceVu0InnerProduct(pPoly3->mNor, move_vec);
                    if ((pExcept->mFlag & 4) && !(ftmp <= thang0)) continue;
                    if (ftmp < thang1) {
                        if (check_num1 >= 1024) break;
                        *seqp1++ = pPoly3;
                        check_num1++;
                    } else {
                        if (check_num2 >= 1024) break;
                        *seqp2++ = pPoly3;
                        check_num2++;
                    }
                }
            }
        }
    }
    pNum[0] = check_num1;
    pNum[1] = check_num2;
    Adj_scr_man_check_cnt_add(mpMan, 1);
}

#endif
