#ifndef RECOVERED_C_TEX_FIX_GROUP_SET_CPP
#define RECOVERED_C_TEX_FIX_GROUP_SET_CPP

// Recovered from c_tex_fix.cpp: classTEX_FIX::group_set at 0x276760,
// 120 bytes.  Guards on `mpWork_adr == 0 || work_no >= mWork_num`, then
// writes a MOD_GROUP_TBL pair into one work record (work_no >= 0) or into
// every record (work_no < 0): pGroup_tbl becomes pTbl, and pGroup_tbl_src
// becomes pGroup_tbl unless pTbl_src is non-null, in which case pGroup_tbl
// becomes pTbl_src.  Returns the first touched record (or 0).
//
// Two scheduling details matter: the guard is a single `||` so both
// failures share one `return 0` block, and the common
// `pWork->pGroup_tbl = pTbl;` must precede the pTbl_src test so it can be
// hoisted into the `bnez` delay (the else arm overwrites it).  The loop is
// `while (cnt-- != 0)` over an advancing copy with the untouched pointer
// kept for the return; the index form and a separate loop local both
// change the register roles.

class MOD_GROUP_TBL {
public:
    unsigned short Num;
    unsigned char Tex_no;
    unsigned char Clut_ofs;
    void *pVert;
    void *pNorm;
    void *pTex;
    void *pMat;
};

class TEX_FIX_WORK {
public:
    MOD_GROUP_TBL *pGroup_tbl;
    MOD_GROUP_TBL *pGroup_tbl_src;
    int tex_U;
    int tex_V;
};

class classTEX_FIX {
public:
    void *mpModel;
    int mWork_num;
    TEX_FIX_WORK *mpWork_adr;

    TEX_FIX_WORK *group_set(MOD_GROUP_TBL *pTbl, MOD_GROUP_TBL *pTbl_src,
                            int work_no);
};

TEX_FIX_WORK *classTEX_FIX::group_set(MOD_GROUP_TBL *pTbl,
                                      MOD_GROUP_TBL *pTbl_src,
                                      int work_no)
{
    TEX_FIX_WORK *pWork_top = mpWork_adr;
    int cnt = mWork_num;
    if (pWork_top == 0 || work_no >= cnt)
        return 0;
    TEX_FIX_WORK *pWork = pWork_top;
    if (work_no >= 0) {
        pWork = pWork_top + work_no;
        cnt = 1;
    }
    TEX_FIX_WORK *pWork_ret = pWork;
    while (cnt-- != 0) {
        pWork->pGroup_tbl = pTbl;
        if (pTbl_src == 0)
            pWork->pGroup_tbl_src = pWork->pGroup_tbl;
        else
            pWork->pGroup_tbl = pTbl_src;
        pWork++;
    }
    return pWork_ret;
}

#endif
