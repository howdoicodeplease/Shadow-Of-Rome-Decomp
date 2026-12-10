#ifndef RECOVERED_C_EM_CTRLCODE_VALUE_CALC_LLI_CPP
#define RECOVERED_C_EM_CTRLCODE_VALUE_CALC_LLI_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::value_calc(long,
// long, int) at 0x22e4b0, 348 bytes.  ope 0..3 are +, -, *, /; 4..6 are
// &, |, ^; 7 is ~v0; 8 is v0 & ~v1; 9 returns |v0|; 10 returns
// (v0 * v1) / 100 and 11 returns (v0 * (100 - v1)) / 100.  All results are
// truncated to the signed integer return type (the dsll32/dsra32 pair on
// each arm), and 64-bit multiply/divide go through __muldi3 (0x129ae0) and
// __divdi3 (0x129b58).  Other ope values return 0.
//
// Case 9 must be a ternary: `v0 = v0 < 0 ? -v0 : v0; return v0;` avoids
// the two join nops that the plain `if (v0 < 0) v0 = -v0;` form inserts.
// The dense 12-entry table is pinned at 0x49f4d0 with --rodata.

class classEM_CTRLCODE {
public:
    int value_calc(long v0, long v1, int ope);
};

int classEM_CTRLCODE::value_calc(long v0, long v1, int ope)
{
    switch (ope) {
    case 0:
        return v0 + v1;
    case 1:
        return v0 - v1;
    case 2:
        return v0 * v1;
    case 3:
        return v0 / v1;
    case 4:
        return v0 & v1;
    case 5:
        return v0 | v1;
    case 6:
        return v0 ^ v1;
    case 7:
        return ~v0;
    case 8:
        return v0 & ~v1;
    case 9:
        v0 = v0 < 0 ? -v0 : v0;
        return v0;
    case 10:
        return v0 * v1 / 100;
    case 11:
        return v0 * (100 - v1) / 100;
    }
    return 0;
}

#endif
