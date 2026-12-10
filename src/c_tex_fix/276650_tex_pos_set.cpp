// Recovered from c_tex_fix.cpp: tex_pos_set at 0x276650, 268 bytes.
// exact

#ifndef RECOVERED_TEX_POS_SET_CPP
#define RECOVERED_TEX_POS_SET_CPP

struct MOD_GROUP_TBL;

class classMODEL_BASE {
public:
    void tex_move(MOD_GROUP_TBL *, MOD_GROUP_TBL *, int, int);
};

struct TEX_FIX_WORK {
    MOD_GROUP_TBL *pGt0;
    MOD_GROUP_TBL *pGt1;
    int u;
    int v;
};

class classTEX_FIX {
public:
    classMODEL_BASE *mpMod;
    int mNum;
    TEX_FIX_WORK *mpWork;
    TEX_FIX_WORK *tex_pos_set(int u, int v, int work_no);
};

TEX_FIX_WORK *classTEX_FIX::tex_pos_set(int u, int v, int work_no)
{
    TEX_FIX_WORK *pWork_top;
    TEX_FIX_WORK *pWork;
    int cnt;
    int du;
    int dv;

    pWork = mpWork;
    cnt = mNum;
    if (!mpMod)
        return 0;
    if (!pWork || !(work_no < cnt))
        return 0;
    if (work_no >= 0) {
        cnt = 1;
        pWork += work_no;
    }
    pWork_top = pWork;
    while (cnt--) {
        du = u - pWork->u;
        dv = v - pWork->v;
        mpMod->tex_move(pWork->pGt0, pWork->pGt1, du, dv);
        pWork->u += du;
        pWork->v += dv;
        pWork++;
    }
    return pWork_top;
}

#endif
