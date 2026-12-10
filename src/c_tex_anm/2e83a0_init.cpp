// Recovered from c_tex_anm.cpp: init at 0x2e83a0, 780 bytes.
// classTEX_ANM::init(model, init tbl): work_set member inline used twice

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classTEX_ANM::init (0x2e83a0): sets up texture animations for a model
// from an init table (ended by parts_no -1). An entry with group_no -1
// animates every group of the part, otherwise just that group. Returns
// the work array.

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

class MOD_GROUP_TBL {
public:
    unsigned char _pad_0[0x1c];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x30];
    MOD_GROUP_TBL *pGroup_tbl;          // +0x30
    unsigned char Group_num;            // +0x34
    unsigned char _pad_35[0x50 - 0x35];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MD_PARTS_WORK *mpParts;             // +0x78
};

class TEX_ANM_PAT_TBL {
public:
    short pos_x;
    short pos_y;
    short cnt;
    short flag;
};

class TEX_ANM_WORK {
public:
    signed char be_flag;
    signed char work_no;
    signed char pat_type;
    signed char reserved[1];
    short pat_no;
    short pat_cnt;
    TEX_ANM_PAT_TBL *pPat_tbl_adr;
};

class TEX_ANM_INIT_TBL {
public:
    signed char parts_no;
    signed char group_no;
    signed char reserved[2];
    TEX_ANM_PAT_TBL *pPat_tbl;
};

class TEX_FIX_WORK;

class classTEX_FIX {
public:
    classMODEL_BASE *mpModel;
    int mWork_num;
    TEX_FIX_WORK *mpWork_adr;

    void init(classMODEL_BASE *, int);
    void group_set(MOD_GROUP_TBL *, MOD_GROUP_TBL *, int);
    void tex_pos_set(int, int, int);
};

class classTEX_ANM {
public:
    classTEX_FIX mTex;
    int mWork_num;
    TEX_ANM_WORK *mpWork_adr;

    TEX_ANM_WORK *init(classMODEL_BASE *, TEX_ANM_INIT_TBL *);

    void work_set(MOD_GROUP_TBL *pGroup, TEX_ANM_PAT_TBL *pPat, int work)
    {
        if (mpWork_adr && work < mWork_num) {
            TEX_ANM_WORK *pWk = &mpWork_adr[work];
            pWk->be_flag = 1;
            pWk->work_no = work;
            pWk->pPat_tbl_adr = pPat;
            pWk->pat_no = 0;
            pWk->pat_cnt = pWk->pPat_tbl_adr[pWk->pat_no].cnt;
            mTex.group_set(pGroup, 0, work);
            TEX_ANM_PAT_TBL *p = &pWk->pPat_tbl_adr[pWk->pat_no];
            mTex.tex_pos_set(p->pos_x, p->pos_y >> 1, pWk->work_no);
        }
    }
};

extern classHEAP DAT_004bd6c0;

void Clear_mem(unsigned int *, unsigned int *);

TEX_ANM_WORK *classTEX_ANM::init(classMODEL_BASE *pModel, TEX_ANM_INIT_TBL *pInit_tbl)
{
    TEX_ANM_INIT_TBL *pTbl;
    int work;
    int i;

    work = 0;
    for (pTbl = pInit_tbl; pTbl->parts_no != -1; pTbl++) {
        if (pTbl->group_no == -1) {
            work += pModel->mpParts[pTbl->parts_no].Group_num;
        } else {
            work++;
        }
    }
    mTex.init(pModel, work);
    mWork_num = work;
    mpWork_adr = 0;
    if (work) {
        mpWork_adr = (TEX_ANM_WORK *)DAT_004bd6c0.malloc(work * sizeof(TEX_ANM_WORK), 16);
        if (mpWork_adr) {
            Clear_mem((unsigned int *)mpWork_adr, (unsigned int *)(mpWork_adr + work));
        }
    }
    work = 0;
    for (pTbl = pInit_tbl; pTbl->parts_no != -1; pTbl++) {
        if (pTbl->group_no == -1) {
            for (i = 0; i < pModel->mpParts[pTbl->parts_no].Group_num; i++) {
                work_set(&pModel->mpParts[pTbl->parts_no].pGroup_tbl[i], pTbl->pPat_tbl, work++);
            }
        } else {
            work_set(&pModel->mpParts[pTbl->parts_no].pGroup_tbl[pTbl->group_no], pTbl->pPat_tbl, work++);
        }
    }
    return mpWork_adr;
}

#endif
