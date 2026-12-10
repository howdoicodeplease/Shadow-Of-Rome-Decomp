// Pl_guard_ck  0x15ea60  (136 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_guard_ck(classPLAYER *pPl)
//   classWEAPON *pWep_rh = pPl->mpWeapon[0];
//   classWEAPON *pWep_lh = pPl->mpWeapon[1];
//   if (pPl->mAttribute & 0xc0) return 0;          // first rejection inline
//   if (!(pPl->mPad_custom.On & 0x1000000)) goto ret0;
//   if (pWep_rh == 0) goto ret1;
//   if (pWep_rh->mWep_equip_flag & 0x400000000) goto ret1;
//   if (pWep_lh == 0) goto ret0;
//   if (!(pWep_lh->mWep_equip_flag & 0x20000000)) goto ret0;
// ret1: return 1; ret0: return 0;
//
// Same shared-label recipe as Pl_lockon_ck: the first rejection keeps its own
// return-0, the later 1/0 rejections share the ret1/ret0 tail blocks.  Both
// weapon pointers must be declared before the first test so the scheduler can
// put their loads in the first branch's shadow.  Verified byte-exact.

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

extern "C" unsigned int Pl_guard_ck__FP11classPLAYER(classPLAYER *pPl)
{
    classWEAPON *pWep_rh = pPl->mpWeapon[0];
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if (pPl->mAttribute & 0xc0)
        return 0;
    if ((pPl->mPad_on & 0x1000000) == 0)
        goto ret0;
    if (pWep_rh == 0)
        goto ret1;
    if (pWep_rh->mWep_equip_flag & 0x400000000UL)
        goto ret1;
    if (pWep_lh == 0)
        goto ret0;
    if ((pWep_lh->mWep_equip_flag & 0x20000000UL) == 0)
        goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}
