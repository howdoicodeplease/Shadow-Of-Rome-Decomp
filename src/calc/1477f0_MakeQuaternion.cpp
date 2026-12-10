// MakeQuaternion  0x1477f0  (108 B)  from calc.cpp
// Builds a rotation quaternion from the sine table at 0x4232f0.  The short
// angle r is halved in place and used for both the sine and cosine entries:
// sin lookup at r & 0xfff, cosine at (r + 0x400) & 0xfff; the vector part is
// scaled by the sine and q[3] is the cosine.
//
// The in-place `r >>= 1;` is essential: because r is a short lvalue, MWCC
// emits the arithmetic shift followed by the short truncation
// (dsll32/dsra32), exactly as retail.  An int half-angle drops the truncation
// and changes nine words.  Verified byte-exact.

extern float DAT_004232f0[];

void MakeQuaternion(float *q, float *v0, short r);

void MakeQuaternion(float *q, float *v0, short r)
{
    r >>= 1;
    float s = DAT_004232f0[r & 0xfff];
    q[0] = v0[0] * s;
    q[1] = v0[1] * s;
    q[2] = v0[2] * s;
    q[3] = DAT_004232f0[(r + 0x400) & 0xfff];
}
