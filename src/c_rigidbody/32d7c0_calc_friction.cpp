// Recovered from c_rigidbody.cpp: calc_friction at 0x32d7c0, 428 bytes.
// calc_friction

#ifndef RECOVERED_CALC_FRICTION_CPP
#define RECOVERED_CALC_FRICTION_CPP

// Recovered from c_rigidbody.cpp: calc_friction at 0x32d7c0, 428 bytes.
// The friction impulse that stops a rigid body's contact point: solves
// K f = -vel, with K the body's inverse effective-mass matrix at p (by LU
// decomposition), and clamps the result to the length maxf. The impulse is
// zero when K is singular. The mangled name has a seventh, unused float *
// parameter that the DWARF does not name.

#include "include/vu0.h"

extern "C" void calc_mass_matrix(float (*)[4], float, float *, float *);
extern "C" float lu(float (*)[3], int *);
extern "C" void solve(float (*)[3], float *, int *, float *);
extern "C" float sqrtf(float);

void calc_friction(float * out_f, float mass, float * Ig, float * p, float * vel, float maxf, float * unused)
{
    sceVu0FMATRIX mm;
    float a[3][3];
    float b[3];
    float x[3];
    int idx[3];
    float det;
    float ll;
    float rr;

    calc_mass_matrix(mm, mass, Ig, p);
    a[0][0] = mm[0][0];
    a[0][1] = mm[0][1];
    a[0][2] = mm[0][2];
    a[1][0] = mm[1][0];
    a[1][1] = mm[1][1];
    a[1][2] = mm[1][2];
    a[2][0] = mm[2][0];
    a[2][1] = mm[2][1];
    a[2][2] = mm[2][2];
    b[0] = -vel[0];
    b[1] = -vel[1];
    b[2] = -vel[2];
    det = lu(a, idx);
    if (det != 0.0f) {
        solve(a, b, idx, x);
    }
    sceVu0FVECTOR zero_vec = {0.0f, 0.0f, 0.0f, 0.0f};
    sceVu0CopyVector(out_f, zero_vec);
    if (det != 0.0f) {
        rr = maxf * maxf;
        out_f[0] = x[0];
        out_f[1] = x[1];
        out_f[2] = x[2];
        ll = out_f[0] * out_f[0] + out_f[1] * out_f[1] + out_f[2] * out_f[2];
        if (ll > rr && ll > 0.0f) {
            sceVu0ScaleVector(out_f, out_f, sqrtf(rr / ll));
        }
    }
}

#endif
