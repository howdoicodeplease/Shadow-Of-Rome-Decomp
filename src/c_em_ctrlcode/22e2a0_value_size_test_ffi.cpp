#ifndef RECOVERED_C_EM_CTRLCODE_VALUE_SIZE_TEST_FFI_CPP
#define RECOVERED_C_EM_CTRLCODE_VALUE_SIZE_TEST_FFI_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::value_size_test(float,
// float, int) at 0x22e2a0, 280 bytes.  Same sign normalisation and
// comparison table as the long overload: 0 ==, 1 !=, 2 >, 3 >=, 4 <, 5 <=;
// 6..9 and all other values return 0.
//
// Cases 6..9 must be present as empty `break;` labels: they make the jump
// table span 0..9 (bound 10) while their entries point at the trailing
// `return 0` block, exactly like retail.  Giving them a `return 0;` body
// instead creates a second zero block and an extra `b`, and omitting them
// shrinks the bound to 6.  The table is pinned at 0x49f470 with --rodata.

class classEM_CTRLCODE {
public:
    int value_size_test(float v0, float v1, int term);
};

int classEM_CTRLCODE::value_size_test(float v0, float v1, int term)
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
    case 7:
    case 8:
    case 9:
        break;
    }
    return 0;
}

#endif
