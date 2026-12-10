// Om_jnt_make_matrix  0x1d95e0  (100 B)  from om_sub.cpp
// Builds a joint matrix while preserving its translation.  Saves the floats at
// +0x30/+0x34/+0x38, calls Vu0_make_matrix_ZYX(p, p+0xc0), then restores the
// saved translation.  The restore is intentionally duplicated: retail stores
// the same three floats twice after the call, and MWCC keeps both sets.
// Verified byte-exact.

class _JNT_WK {
public:
    char pad[0x100];
};

extern "C" void Vu0_make_matrix_ZYX(void *, void *);

void Om_jnt_make_matrix(_JNT_WK *p)
{
    char *q = (char *)p;
    float x = *(float *)(q + 0x30);
    float y = *(float *)(q + 0x34);
    float z = *(float *)(q + 0x38);
    Vu0_make_matrix_ZYX(p, q + 0xc0);
    *(float *)(q + 0x30) = x;
    *(float *)(q + 0x34) = y;
    *(float *)(q + 0x38) = z;
    *(float *)(q + 0x30) = x;
    *(float *)(q + 0x34) = y;
    *(float *)(q + 0x38) = z;
}
