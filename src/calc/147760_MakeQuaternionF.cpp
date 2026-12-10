// MakeQuaternionF  0x147760  (132 B)  from quaternion.cpp
// Builds a float quaternion from an axis and a float angle:
//   half = angle / 2.0f;
//   s = sinf(half);
//   q[0..2] = v[0..2] * s;
//   q[3] = cosf(half);
// The halving must be written as two steps (`float half = angle; half =
// half / 2.0f;`).  The one-expression divide lets MWCC fuse the copy into
// div.s and drops the retail `mov.s f20,f12`; the function is then 128 B.
// sinf/cosf are the 0x11f6b0 / 0x11f410 helpers.  Verified byte-exact.

extern "C" float f_sin(float);
extern "C" float f_cos(float);

void MakeQuaternionF(float *q, float *v, float angle)
{
    float half = angle;
    half = half / 2.0f;
    float s = f_sin(half);
    q[0] = v[0] * s;
    q[1] = v[1] * s;
    q[2] = v[2] * s;
    q[3] = f_cos(half);
}
