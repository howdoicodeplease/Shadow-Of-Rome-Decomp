// Pl_attack_ck_cmd_tuki  0x15e1f0  (228 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_attack_ck_cmd_tuki(classPLAYER *pPl)
//   classWEAPON *pWep_rh = pPl->mpWeapon[0];
//   if (pPl->mInput_move.Spd < 9.0f ||
//       ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y)) > 1024)
//       return 0;
//   if ((pPl->m7f4 & 0x20000) == 0) goto ret0;
//   if (pWep_rh != 0 &&
//       (pWep_rh->mWep_equip_flag & 0x2000000) == 0)
//       goto ret0;
//   Pl_lockon_param_set(pPl, 2, 17);
//   return 1;
// ret0: return 0;
//
// `> 1024` (not `>= 1025`) is what puts the slti result in at and gives
// retail's bnez-at continue path.  The Pl_lockon_param_set call again uses a
// 3-argument alias so a3 stays untouched.  Verified byte-exact.

struct PL_MOVE_INPUT {
    float Pos[4];
    float Spd;
    float Spd_old;
    float Rad;
    short Dir_y;
    short Dir_y_old;
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_equip_flag;
};

class classPLAYER {
public:
    char pad0[0xb2];
    short mDir;
    char pad1[0x51c - 0xb4];
    classWEAPON *mpWeapon[13];
    char pad2[0x6a0 - 0x550];
    PL_MOVE_INPUT mInput_move;
    char pad3[0x7ec - 0x6c0];
    unsigned int mPad_on;
    char pad4[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

extern "C" int Dir_value_get__Fi(int);
extern "C" int Pl_lockon_param_set3(classPLAYER *, int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" unsigned int Pl_attack_ck_cmd_tuki__FP11classPLAYER(
    classPLAYER *pPl)
{
    classWEAPON *pWep_rh = pPl->mpWeapon[0];
    if (pPl->mInput_move.Spd < 9.0f ||
        ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y)) > 1024)
        return 0;
    if ((pPl->m7f4 & 0x20000) == 0)
        goto ret0;
    if (pWep_rh != 0 &&
        (pWep_rh->mWep_equip_flag & 0x2000000UL) == 0)
        goto ret0;
    Pl_lockon_param_set3(pPl, 2, 17);
    return 1;
ret0:
    return 0;
}
