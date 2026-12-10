#ifndef RECOVERED_C_EM_CTRLCODE_REG_VALUE_SIZE_TEST_CPP
#define RECOVERED_C_EM_CTRLCODE_REG_VALUE_SIZE_TEST_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::reg_value_size_test at
// 0x22dfd0, 360 bytes.  Reads two registers with read_reg(this, &ival,
// &fval, reg) and dispatches on the returned types: two integers go to
// value_size_test(long, long, int); an integer/float pair to
// value_size_test(long, (long)(int)fval, int); a float/integer pair to
// value_size_test(float, (float)ival, int); two floats to
// value_size_test(float, float, int).  Any other type combination returns 0.
//
// The float overload is value_size_test (0x22e2a0), not value_calc: the
// retail calls at 0x22e0e4/0x22e104 both target 0x22e2a0.  The
// (float)ival conversion goes through the 64-bit-to-float helper
// __floatdisf at 0x12b410.

class classEM_CTRLCODE {
public:
    int read_reg(long *ival, float *fval, int reg);
    int value_size_test(long v0, long v1, int term);
    int value_size_test(float v0, float v1, int term);

    int reg_value_size_test(int r0, int r1, int term);
};

int classEM_CTRLCODE::reg_value_size_test(int r0, int r1, int term)
{
    long ival0;
    long ival1;
    float fval0;
    float fval1;

    switch (read_reg(&ival0, &fval0, r0)) {
    case 1:
        switch (read_reg(&ival1, &fval1, r1)) {
        case 1:
            return value_size_test(ival0, ival1, term);
        case 2:
            return value_size_test(ival0, (long)(int)fval1, term);
        }
        break;
    case 2:
        switch (read_reg(&ival1, &fval1, r1)) {
        case 1:
            return value_size_test(fval0, (float)ival1, term);
        case 2:
            return value_size_test(fval0, fval1, term);
        }
        break;
    }
    return 0;
}

#endif
