#ifndef RECOVERED_C_EM_CTRLCODE_VALUE_SIZE_TEST_CPP
#define RECOVERED_C_EM_CTRLCODE_VALUE_SIZE_TEST_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::value_size_test at
// 0x22e140, 344 bytes.  Applies optional sign normalisation controlled by
// term bits 0x80/0x40 (v0/v1 become absolute values) and then compares the
// two operands according to term & 0x3f: 0 ==, 1 !=, 2 >, 3 >=, 4 <, 5 <=,
// 6 (v0 & v1) == v1, 7 (v0 & v1) != v1, 8 (v0 & v1) == 0, 9
// (v0 & v1) != 0.  Returns 1 on true, 0 on false or an out-of-range term.
//
// The negates must be ternaries (`v0 = v0 < 0 ? -v0 : v0;`); the nested
// `if (v0 < 0) v0 = -v0;` form falls through without the out-of-line
// `b join; dnegu; join: nop` block and loses 16 bytes.  Each case is
// `if (cond) return 1; break;` so all false paths share the trailing
// `return 0`.  The dense switch emits a jump table, pinned at 0x49f440
// with --rodata.

class classEM_CTRLCODE {
public:
    int value_size_test(long v0, long v1, int term);
};

int classEM_CTRLCODE::value_size_test(long v0, long v1, int term)
{
    if (term & 0x80)
        v0 = v0 < 0 ? -v0 : v0;
    if (term & 0x40)
        v1 = v1 < 0 ? -v1 : v1;
    switch (term & 0x3f) {
    case 0:
        if (v0 == v1)
            return 1;
        break;
    case 1:
        if (v0 != v1)
            return 1;
        break;
    case 2:
        if (v0 > v1)
            return 1;
        break;
    case 3:
        if (v0 >= v1)
            return 1;
        break;
    case 4:
        if (v0 < v1)
            return 1;
        break;
    case 5:
        if (v0 <= v1)
            return 1;
        break;
    case 6:
        if ((v0 & v1) == v1)
            return 1;
        break;
    case 7:
        if ((v0 & v1) != v1)
            return 1;
        break;
    case 8:
        if ((v0 & v1) == 0)
            return 1;
        break;
    case 9:
        if ((v0 & v1) != 0)
            return 1;
        break;
    }
    return 0;
}

#endif
