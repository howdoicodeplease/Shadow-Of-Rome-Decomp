// Pl_lockon_ck  0x15eaf0  (128 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_lockon_ck(classPLAYER *pPl)
//   classWEAPON *pWep_lh = pPl->mpWeapon[1];
//   if (!(pPl->mPad_custom.On & 0x10000)) goto ret0;
//   if ((pPl->mAttribute & 0xc0) == 0) return 1;
//   if (!(pPl->mPad_custom.On & 0x400000)) goto ret1;
//   if (pWep_lh == 0) goto ret2;
//   if (!(pWep_lh->mWep_equip_flag & 0x800000000000)) goto ret2;
// ret1: return 1; ret2: return 2; ret0: return 0;
//
// This is the shared-label recipe used by the sibling Pl_turn_ck/Pl_step_ck:
// the first rejection jumps to the final ret0 block, the two 1/2 rejections
// share the ret1/ret2 blocks, and the label order (ret1, ret2, ret0) is what
// gives retail's block layout.  The pWep_lh load at function scope lets the
// scheduler place it in the first test's delay slot.  Verified byte-exact.

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_equip_flag;
};

class classPLAYER {
public:
    char pad0[0x448];
    unsigned long mAttribute;
    char pad1[0x51c - 0x450];
    classWEAPON *mpWeapon[13];
    char pad2[0x7ec - 0x550];
    unsigned int mPad_on;
};

extern "C" unsigned int Pl_lockon_ck__FP11classPLAYER(classPLAYER *pPl)
{
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if ((pPl->mAttribute & 0xc0) == 0)
        return 1;
    if ((pPl->mPad_on & 0x400000) == 0)
        goto ret1;
    if (pWep_lh == 0)
        goto ret2;
    if ((pWep_lh->mWep_equip_flag & 0x800000000000UL) == 0)
        goto ret2;
ret1:
    return 1;
ret2:
    return 2;
ret0:
    return 0;
}
