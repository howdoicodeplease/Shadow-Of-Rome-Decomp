// Recovered from c_adj_scr_man.cpp: add_poly3_prims at 0x1449b0, 612 bytes.
// small clean C

// classADJ_SCR_MAN::add_poly3_prims  0x1449b0  (612 bytes)
// Registers a triangle array as a collision model: allocates a model work,
// appends it to the manager's model work list, chains the triangles into a
// doubly linked list numbered from 0, stores the count in the handle and
// builds the base and extra grid index lists. Returns the triangle count,
// or 0 while the manager is locked or when allocation fails.

#ifndef RECOVERED_ADD_POLY3_PRIMS_CPP
#define RECOVERED_ADD_POLY3_PRIMS_CPP

class classHEAP;
class classWORK_CORE;

struct ADJ_SCR_PRIM_POLY3 {
    ADJ_SCR_PRIM_POLY3 *pPrev;          // +0x00
    ADJ_SCR_PRIM_POLY3 *pNext;          // +0x04
    unsigned short id;                  // +0x08
    unsigned char m0a;                  // +0x0a
    unsigned char _pad_b[0x70 - 0xb];
};

struct ADJ_SCR_MODEL_WORK {
    int mNum;                           // +0x00
    unsigned char _pad_4[4];
    ADJ_SCR_PRIM_POLY3 *mpPoly3;        // +0x08
    void *mpIdx[2];                     // +0x0c
    ADJ_SCR_MODEL_WORK *mpPrev;         // +0x14
    ADJ_SCR_MODEL_WORK *mpNext;         // +0x18
    classWORK_CORE *mpParent;           // +0x1c
};

struct ADJ_SCR_PRIM_HANDLE {
    ADJ_SCR_MODEL_WORK *pWork;          // +0x00
    ADJ_SCR_PRIM_POLY3 *pPrim;          // +0x04
    int num;                            // +0x08
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x40];
    short mBase_div_num;                  // +0x40
    short mEx_div_num;                    // +0x42
    unsigned char _pad_44[4];
    int mLock;                            // +0x48
    unsigned char _pad_4c[0x58 - 0x4c];
    ADJ_SCR_MODEL_WORK *mpModel_work_tag;  // +0x58
    ADJ_SCR_MODEL_WORK *mpModel_work_last; // +0x5c
    int add_poly3_prims(ADJ_SCR_PRIM_HANDLE *pHandle, classWORK_CORE *pParent, ADJ_SCR_PRIM_POLY3 *pPrim, int prim_num);
    int work_grid_list_create(ADJ_SCR_MODEL_WORK *pWork, int grid_type, int div_num);
};

extern unsigned char DAT_004bd6c0[];

extern "C" {
void *malloc(classHEAP *, unsigned int, int);
void *memset(void *, int, unsigned int);
}

static inline ADJ_SCR_MODEL_WORK *model_work_alloc(classADJ_SCR_MAN *pMan)
{
    ADJ_SCR_MODEL_WORK *pWork;

    pWork = (ADJ_SCR_MODEL_WORK *)malloc((classHEAP *)DAT_004bd6c0, sizeof(ADJ_SCR_MODEL_WORK), 16);
    if (!pWork) return 0;
    memset(pWork, 0, sizeof(ADJ_SCR_MODEL_WORK));
    pWork->mpNext = 0;
    pWork->mpPrev = pMan->mpModel_work_last;
    if (!pMan->mpModel_work_last)
        pMan->mpModel_work_tag = pWork;
    else
        pMan->mpModel_work_last->mpNext = pWork;
    pMan->mpModel_work_last = pWork;
    return pWork;
}

int classADJ_SCR_MAN::add_poly3_prims(ADJ_SCR_PRIM_HANDLE *pHandle, classWORK_CORE *pParent, ADJ_SCR_PRIM_POLY3 *pPrim, int prim_num)
{
    ADJ_SCR_MODEL_WORK *pWork;
    int i;
    ADJ_SCR_PRIM_POLY3 *pLast;

    if (mLock) return 0;
    pWork = model_work_alloc(this);
    if (!pWork) return 0;
    pHandle->pWork = pWork;
    pWork->mpParent = pParent;
    pWork->mpPoly3 = pPrim;
    pWork->mNum = prim_num;
    pLast = 0;
    for (i = 0; i < prim_num - 1; i++, pPrim++) {
        pPrim->pPrev = pLast;
        pPrim->pNext = pPrim + 1;
        pPrim->id = i;
        pPrim->m0a = 0;
        pLast = pPrim;
    }
    pPrim->pPrev = pLast;
    pPrim->pNext = 0;
    pPrim->id = i;
    pPrim->m0a = 0;
    pHandle->num = prim_num;
    work_grid_list_create(pWork, 0, mBase_div_num);
    work_grid_list_create(pWork, 1, mEx_div_num);
    return prim_num;
}

#endif
