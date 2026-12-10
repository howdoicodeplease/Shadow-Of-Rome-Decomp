// Pl_attack_ck_cmd_kick  0x15e110  (224 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_attack_ck_cmd_kick(classPLAYER *pPl)
//   if (pPl->mInput_move.Spd < 9.0f ||
//       ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y)) < 1024)
//       return 0;
//   if ((pPl->m7f4 & 0x60000) == 0) goto ret0;
//   if (pPl->m4ca != 0) goto ret0;
//   if (frame_no_get(pPl->mpMotion_spline, 0) >= 18) goto ret0;
//   Pl_lockon_param_set(pPl, 3, 0x411);
//   return 1;
// ret0: return 0;
//
// The two first checks are one short-circuit `||`; the ABS macro evaluates the
// Dir_value_get call three times (condition, negative arm, positive arm), which
// is exactly retail's three jal sites.  0x60000 (not 6) is the m7f4 mask.
// The Pl_lockon_param_set call passes only a0/a1/a2: the fourth register is
// untouched, so the source calls a 3-argument alias bound to 0x159cf0.
// Verified byte-exact.

struct PL_MOVE_INPUT {
    float Pos[4];
    float Spd;
    float Spd_old;
    float Rad;
    short Dir_y;
    short Dir_y_old;
};

class classMOTION_SPLINE;

class classPLAYER {
public:
    char pad0[0xb2];
    short mDir;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad2[0x4ca - 0x220];
    signed char m4ca;
    char pad3[0x6a0 - 0x4cb];
    PL_MOVE_INPUT mInput_move;
    char pad4[0x7ec - 0x6c0];
    unsigned int mPad_on;
    char pad5[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

extern "C" int Dir_value_get__Fi(int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
extern "C" int Pl_lockon_param_set3(classPLAYER *, int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" unsigned int Pl_attack_ck_cmd_kick__FP11classPLAYER(
    classPLAYER *pPl)
{
    if (pPl->mInput_move.Spd < 9.0f ||
        ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y)) < 1024)
        return 0;
    if ((pPl->m7f4 & 0x60000) == 0)
        goto ret0;
    if (pPl->m4ca != 0)
        goto ret0;
    if (frame_no_get__18classMOTION_SPLINEFUi(pPl->mpMotion_spline, 0) >= 18)
        goto ret0;
    Pl_lockon_param_set3(pPl, 3, 0x411);
    return 1;
ret0:
    return 0;
}
