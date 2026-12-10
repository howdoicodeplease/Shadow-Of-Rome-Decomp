#ifndef RECOVERED_GCC_WRAPPER_D_UTOD_CPP
#define RECOVERED_GCC_WRAPPER_D_UTOD_CPP

// Recovered from gcc_wrapper.c: _d_utod at 0x100230, 84 bytes.
// Soft-float unsigned-int-to-double wrapper.  The "double" travels in the
// 64-bit GPR (the SDK's gcc wrapper uses the soft-float convention), so the
// body is written with unsigned long long values: zero-extend ui, and for a
// non-positive value convert (n >> 1) | (n & 1) and add the result to itself;
// otherwise convert n directly.  The 64-bit local is required: testing the
// cast parameter directly makes MWCC extend into v0 and re-extend into a0.

extern "C" unsigned long long func_12b368(unsigned long long);
extern "C" unsigned long long func_12bcb8(unsigned long long,
                                           unsigned long long);

extern "C" unsigned long long _d_utod(unsigned int ui)
{
    unsigned long long n = ui;

    if ((long long)n > 0) {
        return func_12b368(n);
    }
    unsigned long long v1 = n >> 1;
    unsigned long long v0 = n & 1;
    unsigned long long f = func_12b368(v1 | v0);
    return func_12bcb8(f, f);
}

#endif
