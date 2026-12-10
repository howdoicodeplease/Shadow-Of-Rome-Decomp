// em22_model_ctrl  0x354330  (220 bytes)  from em22.cpp
// classEMNPC_EX::em22_model_ctrl.  Same head as em2e_model_ctrl: resolve the
// ADJ_OBJ_WORK at pEm + 0x280, latch 0/1 into the returned byte from the
// EM22_FREE flag at pEm + 0x9a0 + 0x1c, then clear the flag.  Models 0 and 1
// additionally walk the eight joint indices in DAT_004b1618 and set bit 4 of
// _JNT_WK::mD6 for each entry.
//
// The eight-byte table copy must be `__memcpy(jnt_tbl, DAT_004b1618, 8)`.
// A plain `*(unsigned long long *)jnt_tbl = ...` folds the destination into
// `sd v0,56(sp)`, while the intrinsic materialises it in v1
// (`addiu v1,sp,56`, then `sd v0,0(v1)` in the call delay slot) exactly as
// retail does; everything after the prologue then aligns.  The intrinsic
// only exists from MWCC 3.0b38 on, so the older 3.0-011126 compiler used by
// compile_all gets the plain qword form (it is not byte-checked there).  The mode test must
// be the stacked `case 0: case 1:` switch (front end emits the cases in
// reverse label order) and the base must be reloaded through pEm->m0d0 inside
// the loop so MWCC keeps the `lw v1,208(s0)` in the loop body.

class EM22_FREE {
public:
    char pad1c[0x1c];
    unsigned char m1c;
};

class _JNT_WK {
public:
    char padD6[0xd6];
    unsigned short mD6;
    char padE0[0xe0 - 0xd8];
};

class classEMNPC_EX {
public:
    char padD0[0xd0];
    _JNT_WK *m0d0;
};

extern unsigned char DAT_004b1618[8] __attribute__((section(".sdata")));
extern "C" void *FUN_00171eb0(void *, int);

void em22_model_ctrl(classEMNPC_EX *pEm)
{
    unsigned char jnt_tbl[8];
#if __MWERKS__ >= 0x3001
    __memcpy(jnt_tbl, DAT_004b1618, 8);
#else
    *(unsigned long long *)jnt_tbl = *(unsigned long long *)DAT_004b1618;
#endif
    EM22_FREE *pFree = (EM22_FREE *)((char *)pEm + 0x9a0);
    unsigned char *r =
        (unsigned char *)FUN_00171eb0((char *)pEm + 0x280, 0);
    if (r != 0) {
        if (pFree->m1c != 0)
            *r = 0;
        else
            *r = 1;
    }
    pFree->m1c = 0;
    unsigned char mode = *(unsigned char *)((char *)pEm + 0x11);
    switch (mode) {
    case 0:
    case 1:
        for (int i = 0; i < 8; i++) {
            _JNT_WK *pJnt = &pEm->m0d0[jnt_tbl[i]];
            if (pJnt != 0) {
                pJnt->mD6 |= 0x10;
            }
        }
        break;
    }
}
