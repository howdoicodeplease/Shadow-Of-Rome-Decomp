// Recovered from c_tex_anm.cpp: move at 0x2e8280, 280 bytes.
// classTEX_ANM::move: inline bool helper for pat counter

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

class classMODEL_BASE;
class TEX_FIX_WORK;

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

class classTEX_FIX {
public:
    classMODEL_BASE *mpModel;
    int mWork_num;
    TEX_FIX_WORK *mpWork_adr;
    void tex_pos_set(int, int, int);
};

class classTEX_ANM {
public:
    classTEX_FIX mTex;
    int mWork_num;
    TEX_ANM_WORK *mpWork_adr;
    void move();
};

static inline int pat_update(TEX_ANM_WORK *pWork)
{
    if (--pWork->pat_cnt == 0) {
        if (pWork->pPat_tbl_adr[pWork->pat_no].flag & 0x8000)
            pWork->pat_no = 0;
        else if (!(pWork->pPat_tbl_adr[pWork->pat_no].flag & 0x4000))
            pWork->pat_no++;
        pWork->pat_cnt = pWork->pPat_tbl_adr[pWork->pat_no].cnt;
        return 1;
    }
    return 0;
}

void classTEX_ANM::move()
{
    TEX_ANM_WORK *pWork;
    int i;

    pWork = mpWork_adr;
    if (pWork == 0)
        return;
    for (i = 0; i < mWork_num; i++, pWork++) {
        if (pWork->be_flag) {
            if (pat_update(pWork)) {
                TEX_ANM_PAT_TBL *p = &pWork->pPat_tbl_adr[pWork->pat_no];
                mTex.tex_pos_set(p->pos_x, p->pos_y >> 1, pWork->work_no);
            }
        }
    }
}

#endif
