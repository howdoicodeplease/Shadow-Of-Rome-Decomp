// Pl_stepwalk_ck  0x15e920  (152 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_stepwalk_ck(classPLAYER *pPl)
//   classWEAPON *pWep_lh = pPl->mpWeapon[1];
//   if (!(pPl->mPad_custom.On & 0x10000)) goto ret0;
//   if (pPl->mInput_move.Spd <= 2.0f) goto ret0;
//   if ((pPl->mAttribute & 0xc0) == 0) return 1;
//   if (!(pPl->mPad_custom.On & 0x400000)) goto ret1;
//   if (pWep_lh == 0) goto ret2;
//   if (!(pWep_lh->mWep_equip_flag & 0x800000000000)) goto ret2;
// ret1: return 1; ret2: return 2; ret0: return 0;
//
// The shared-label recipe of Pl_step_ck with the additional input-speed gate
// (mInput_move.Spd at +0x6b0).  The 0x40000000 constant is 2.0f, and the
// `<=` comparison is what emits retail's c.le.s/bc1t pair.  Verified byte-exact.

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_equip_flag;
};

struct PL_MOVE_INPUT {
    float Pos[4];
    float Spd;
    float Spd_old;
    float Rad;
    short Dir_y;
    short Dir_y_old;
};

class classPLAYER {
public:
    char pad0[0x448];
    unsigned long mAttribute;
    char pad1[0x51c - 0x450];
    classWEAPON *mpWeapon[13];
    char pad2[0x6a0 - 0x550];
    PL_MOVE_INPUT mInput_move;
    char pad3[0x7ec - 0x6c0];
    unsigned int mPad_on;
};

extern "C" unsigned int Pl_stepwalk_ck__FP11classPLAYER(classPLAYER *pPl)
{
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if (pPl->mInput_move.Spd <= 2.0f)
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
