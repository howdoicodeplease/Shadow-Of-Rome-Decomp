// tex_trans_wk_get  0x12f040  (96 bytes)  from c_vram.cpp
// classVRAM::tex_trans_wk_get.  Pops the entry selected by nTex from the
// texture-transfer free list at 0x3a90 and returns the list's previous top.
//
// nTex == 0 returns 0.  The walk is a for loop whose guard breaks when the
// walker is non-null (`if (pTtrwk != 0) break;`) — retail's `bnez` — so only
// nTex > 1 with a null walker advances, and the function otherwise returns the
// old top while unlinking the walker.  The unlink is guarded by
// `if (pTtrwk != 0)` and the final return is pTtrwk_top, not the walker.
//
// `i` must be declared before the two pointers: MWCC then gives i a3, the
// walker a2 and pTtrwk_top v0, matching retail's register roles.

struct _TEX_TRANS_WK {
    _TEX_TRANS_WK *pNext;
};

class classVRAM {
public:
    char pad[0x3a90];
    _TEX_TRANS_WK *mpTex_trans_wk_top;

    _TEX_TRANS_WK *tex_trans_wk_get(unsigned int nTex);
};

_TEX_TRANS_WK *classVRAM::tex_trans_wk_get(unsigned int nTex)
{
    if (nTex == 0) {
        return 0;
    }
    int i;
    _TEX_TRANS_WK *pTtrwk = mpTex_trans_wk_top;
    _TEX_TRANS_WK *pTtrwk_top = pTtrwk;
    for (i = 1; i < nTex; i++) {
        if (pTtrwk != 0) {
            break;
        }
        pTtrwk = pTtrwk->pNext;
    }
    if (pTtrwk != 0) {
        mpTex_trans_wk_top = pTtrwk->pNext;
        pTtrwk->pNext = 0;
    }
    return pTtrwk_top;
}
