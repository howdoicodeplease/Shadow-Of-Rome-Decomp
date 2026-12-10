#ifndef RECOVERED_C_PL_COMMON_PL_CHECK_LADDER_CPP
#define RECOVERED_C_PL_COMMON_PL_CHECK_LADDER_CPP

// Recovered from pl_common.cpp: Pl_check_ladder at 0x167010, 108 bytes.
// Returns 0 unless the player's ladder state byte (+0x16) is 2 or 3 and
// the +0x7f4 word has bit 0x200000 set.  On success it rewrites the
// +0x14 state word as `low_byte + 0x1003d00` and calls
// Pl_damage_result_check_sub(pPl, -1), returning 1.
//
// The range guard must be `v > 1 && v < 4` with an int temp: the
// equivalent `v >= 2 && v < 4` makes MWCC keep the byte in v1 and the
// first predicate in v0, while `> 1` reproduces retail's byte in v0,
// `slti at,v0,2` and the rest of the function instruction-for-instruction.

class LADDER_BYTES {
public:
    unsigned char b14;
    unsigned char b15;
    unsigned char b16;
    unsigned char b17;
};

union LADDER_STATE {
    unsigned int w;
    LADDER_BYTES b;
};

class classPLAYER {
public:
    char pad0[0x14];
    LADDER_STATE mState;
    char pad1[0x7f4 - 0x18];
    unsigned int m7f4;
};

extern void Pl_damage_result_check_sub(classPLAYER *pPl, int mode);

unsigned int Pl_check_ladder(classPLAYER *pPl)
{
    int v = pPl->mState.b.b16;
    if (v > 1 && v < 4) {
        if ((pPl->m7f4 & 0x200000) != 0) {
            pPl->mState.w = pPl->mState.b.b14 + 0x1003d00;
            Pl_damage_result_check_sub(pPl, -1);
            return 1;
        }
    }
    return 0;
}

#endif
