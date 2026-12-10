#ifndef RECOVERED_C_TEX_FIX_INIT_CPP
#define RECOVERED_C_TEX_FIX_INIT_CPP

// Recovered from c_tex_fix.cpp: classTEX_FIX::init at 0x2767e0, 112 bytes.
// Allocates the TEX_FIX_WORK array from the global classHEAP Heap at
// 0x4bd6c0, then clears it through Clear_mem.  The malloc size is spelled
// `work_num << 4`, but the clear end uses `work_num * sizeof(TEX_FIX_WORK)`:
// with two different expressions MWCC keeps the raw work_num in s0 across the
// call and recomputes the shift, which is exactly retail's
// `sll a1,s0,4` / `sll v0,s0,4` pair.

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

TEX_FIX_WORK *classTEX_FIX::init(classMODEL_BASE *pModel, int work_num)
{
    mpModel = pModel;
    mWork_num = work_num;
    mpWork_adr = 0;
    if (work_num != 0) {
        mpWork_adr = (TEX_FIX_WORK *)Heap.malloc(work_num << 4, 16);
        if (mpWork_adr != 0)
            Clear_mem((unsigned int *)mpWork_adr,
                      (unsigned int *)((char *)mpWork_adr + work_num * sizeof(TEX_FIX_WORK)));
    }
    return mpWork_adr;
}

#endif
