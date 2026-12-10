#ifndef RECOVERED_C_TEX_ANM_INIT_CPP
#define RECOVERED_C_TEX_ANM_INIT_CPP

// Recovered from c_tex_anm.cpp: classTEX_ANM::init at 0x2e86b0, 128 bytes.
// classTEX_ANM embeds classTEX_FIX mTex at offset 0 (12 bytes), then
// mWork_num at +0xc and mpWork_adr at +0x10.  The embedded fix init runs
// first, then the 12-byte TEX_ANM_WORK array is allocated from the global
// classHEAP Heap at 0x4bd6c0 and cleared with Clear_mem.  As in
// classTEX_FIX::init, spelling the malloc size as `work_num * 12` and the
// clear end as `work_num * sizeof(TEX_ANM_WORK)` keeps work_num in s0 and
// reproduces retail's two separate *12 sequences.

class classHEAP {
public:
    void *malloc(unsigned int size, int align_mask);
};

extern classHEAP Heap;

extern "C" void Clear_mem(unsigned int *p, unsigned int *end);

class classMODEL_BASE {
};

class TEX_FIX_WORK {
public:
    void *pGroup_tbl;
    void *pGroup_tbl_src;
    int tex_U;
    int tex_V;
};

class classTEX_FIX {
public:
    classMODEL_BASE *mpModel;
    int mWork_num;
    TEX_FIX_WORK *mpWork_adr;

    TEX_FIX_WORK *init(classMODEL_BASE *pModel, int work_num);
};

class TEX_ANM_WORK {
public:
    signed char be_flag;
    signed char work_no;
    signed char pat_type;
    signed char reserved;
    signed short pat_no;
    signed short pat_cnt;
    void *pPat_tbl_adr;
};

class classTEX_ANM {
public:
    classTEX_FIX mTex;
    int mWork_num;
    TEX_ANM_WORK *mpWork_adr;

    TEX_ANM_WORK *init(classMODEL_BASE *pModel, int work_num);
};

TEX_ANM_WORK *classTEX_ANM::init(classMODEL_BASE *pModel, int work_num)
{
    mTex.init(pModel, work_num);
    mWork_num = work_num;
    mpWork_adr = 0;
    if (work_num != 0) {
        mpWork_adr = (TEX_ANM_WORK *)Heap.malloc(work_num * 12, 16);
        if (mpWork_adr != 0)
            Clear_mem((unsigned int *)mpWork_adr,
                      (unsigned int *)((char *)mpWork_adr + work_num * sizeof(TEX_ANM_WORK)));
    }
    return mpWork_adr;
}

#endif
