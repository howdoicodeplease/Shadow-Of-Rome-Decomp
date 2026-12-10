// Recovered from c_adj_scr_man.cpp: work_grid_list_create at 0x145f90, 552 bytes.

#ifndef RECOVERED_WORK_GRID_LIST_CREATE_CPP
#define RECOVERED_WORK_GRID_LIST_CREATE_CPP

class classHEAP;

struct ADJ_SCR_GRID_BIT {
    unsigned int x;
    unsigned int _pad_4;
    unsigned int z;
};

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[4];
    ADJ_SCR_PRIM_POLY3 *pNext;          // +0x04
    unsigned short id;                  // +0x08
    unsigned char _pad_a[6];
    ADJ_SCR_GRID_BIT grid[2];           // +0x10
    unsigned int attr;                  // +0x28
};

struct ADJ_SCR_GRID_INDEX {
    unsigned short *pList;              // +0x00
    int num;                            // +0x04
    int num_a;                          // +0x08
    int num_b;                          // +0x0c
    unsigned char _pad_10[8];
};

struct ADJ_SCR_MODEL_WORK {
    unsigned char _pad_0[8];
    ADJ_SCR_PRIM_POLY3 *pPoly;          // +0x08
    ADJ_SCR_GRID_INDEX *pGrid[2];       // +0x0c
};

class classADJ_SCR_MAN {
public:
    int work_grid_list_create(ADJ_SCR_MODEL_WORK *pWork, int grid_type, int div_num);
};

extern classHEAP DAT_004bd6c0;

extern "C" void *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);

int classADJ_SCR_MAN::work_grid_list_create(ADJ_SCR_MODEL_WORK *pWork, int grid_type, int div_num)
{
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_GRID_INDEX *pIdx;
    int x0;
    int z0;
    unsigned short *pPoly_list;
    unsigned short *pPoly_list_b;

    if (pWork->pPoly == 0) return 0;
    pWork->pGrid[grid_type] = (ADJ_SCR_GRID_INDEX *)malloc__9classHEAPFUii(&DAT_004bd6c0, div_num * (div_num * sizeof(ADJ_SCR_GRID_INDEX)), 16);
    pIdx = pWork->pGrid[grid_type];
    if (pIdx == 0) return 0;
    for (z0 = 0; z0 < div_num; z0++) {
        for (x0 = 0; x0 < div_num; x0++, pIdx++) {
            pPoly3 = pWork->pPoly;
            pIdx->num = 0;
            pIdx->num_b = 0;
            pIdx->num_a = 0;
            for (; pPoly3; pPoly3 = pPoly3->pNext) {
                if ((pPoly3->grid[grid_type].x & (1 << x0)) && (pPoly3->grid[grid_type].z & (1 << z0))) {
                    pIdx->num++;
                }
            }
            pIdx->pList = (unsigned short *)malloc__9classHEAPFUii(&DAT_004bd6c0, pIdx->num * 2, 16);
            if ((pPoly_list = pIdx->pList)) {
                pPoly_list_b = &pPoly_list[pIdx->num - 1];
                for (pPoly3 = pWork->pPoly; pPoly3; pPoly3 = pPoly3->pNext) {
                    if ((pPoly3->grid[grid_type].x & (1 << x0)) && (pPoly3->grid[grid_type].z & (1 << z0))) {
                        if (pPoly3->attr & 5) {
                            *pPoly_list++ = pPoly3->id;
                            pIdx->num_a++;
                        } else {
                            *pPoly_list_b-- = pPoly3->id;
                            pIdx->num_b++;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

#endif
