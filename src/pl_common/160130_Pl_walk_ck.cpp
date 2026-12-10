// Recovered from pl_common.cpp: Pl_walk_ck at 0x160130, 416 bytes.

#ifndef RECOVERED_PL_WALK_CK_CPP
#define RECOVERED_PL_WALK_CK_CPP

// Sibling clone of Pl_run_ck (0x15eb70) onto Pl_walk_ck (0x160130) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Pl_walk_ck  0x15eb70  (384 B)  from pl_common.cpp
//
// Pl_walk_ck at 0x160130, 416 bytes (family port; body rewritten from retail).
// Walking speed is above 2.0 and either at most 9.0 or the 0x400000 pad bit is
// held: returns 1 (with m5d8 set, only when the stick points more than 1024
// away from the facing). Otherwise, still above 2.0 with m5d8 set: 2 when the
// stick is within 256 of the facing. ABS() repeats Dir_value_get three times,
// as retail does. One shared `return 0` at the end, as retail branches there.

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

extern "C" unsigned int Pl_walk_ck__FP11classPLAYER(classPLAYER *pPl)
{
    if (pPl->m5d8 == 0) {
        if (pPl->mInput_move.Spd > 2.0f &&
            (pPl->mInput_move.Spd <= 9.0f || (pPl->mPad_on & 0x400000)))
            return 1;
    } else if (pPl->mInput_move.Spd > 2.0f &&
        (pPl->mInput_move.Spd <= 9.0f || (pPl->mPad_on & 0x400000))) {
        if (ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y + 2048)) > 1024)
            return 1;
    } else if (pPl->mInput_move.Spd > 2.0f) {
        if (ABS(Dir_value_get__Fi(pPl->mDir - pPl->mInput_move.Dir_y + 2048)) < 256)
            return 2;
    }
    return 0;
}

#endif
