// Pl_run_ck  0x15eb70  (384 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_run_ck(classPLAYER *pPl)
//   if (pPl->mRno1 == 23) {
//       if (pPl->mVital <= 0) return 0;
//   } else {
//       if (pPl->mVital < pPl->mVital_max / 2) return 0;
//   }
//   if (pPl->mInput_move.Spd <= 9.0f) goto ret0;
//   if (pPl->mPad_on & 0xc00000) goto ret0;
//   if (pPl->m5d8 == 0) return 1;
//   int ang = ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y + 2048));
//   if (ang >= 1024) return 1;
//   ang = ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y + 2048));
//   if (ang < 257) return 2;
// ret0: return 0;
//
// The ABS macro gives the triple Dir_value_get call per check.  The first
// angle check is `>= 1024` (slti lands in v0); the second is `< 257`
// (slti lands in at).  `+ 2048` is inside the call argument, giving retail's
// addiu in the jal delay slot.  Verified byte-exact.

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
    char pad0[0x15];
    unsigned char mRno1;
    char pad1[0xb2 - 0x16];
    short mDir;
    char pad2[0x384 - 0xb4];
    short mVital_max;
    short mVital_dec;
    short mVital;
    char pad3[0x5d8 - 0x38a];
    unsigned char m5d8;
    char pad4[0x6a0 - 0x5d9];
    PL_MOVE_INPUT mInput_move;
    char pad5[0x7ec - 0x6c0];
    unsigned int mPad_on;
};

extern "C" int Dir_value_get__Fi(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" unsigned int Pl_run_ck__FP11classPLAYER(classPLAYER *pPl)
{
    if (pPl->mRno1 == 23) {
        if (pPl->mVital <= 0)
            return 0;
    } else {
        if (pPl->mVital < pPl->mVital_max / 2)
            return 0;
    }
    if (pPl->mInput_move.Spd <= 9.0f)
        goto ret0;
    if (pPl->mPad_on & 0xc00000)
        goto ret0;
    if (pPl->m5d8 == 0)
        return 1;
    int ang = ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y + 2048));
    if (ang >= 1024)
        return 1;
    ang = ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y + 2048));
    if (ang < 257)
        return 2;
ret0:
    return 0;
}
