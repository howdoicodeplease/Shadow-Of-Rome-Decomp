#ifndef RECOVERED_C_EM_CTRLCODE_VALUE_CALC_FFI_CPP
#define RECOVERED_C_EM_CTRLCODE_VALUE_CALC_FFI_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::value_calc(float,
// float, int) at 0x22e3c0, 232 bytes.  ope 0..3 are +, -, *, /; ope 4..8
// return 0.0f; ope 9 returns |v0|; ope 10 returns (v0 * v1) / 100.0f and
// ope 11 returns (v0 * (100.0f - v1)) / 100.0f.  All other values return
// 0.0f.
//
// Cases 4..8 must be explicit labels on a shared `return 0.0f;`: with only
// 0..3 and 9..11 the holes make MWCC choose a compare chain, while the
// dense 12-entry jump table (pinned at 0x49f4a0 with --rodata) is emitted
// when every value in the span has a case label.  The trailing `return
// 0.0f;` after the switch stays a separate out-of-range block.

class classEM_CTRLCODE {
public:
    float value_calc(float v0, float v1, int ope);
};

float classEM_CTRLCODE::value_calc(float v0, float v1, int ope)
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
    case 5:
    case 6:
    case 7:
    case 8:
        return 0.0f;
    case 9:
        if (v0 < 0)
            v0 = -v0;
        return v0;
    case 10:
        return (v0 * v1) / 100.0f;
    case 11:
        return (v0 * (100.0f - v1)) / 100.0f;
    }
    return 0.0f;
}

#endif
