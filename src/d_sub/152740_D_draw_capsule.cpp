// Recovered from d_sub.cpp: D_draw_capsule at 0x152740, 2032 bytes.
// D_draw_capsule (asm-only list)

#ifndef RECOVERED_D_DRAW_CAPSULE_CPP
#define RECOVERED_D_DRAW_CAPSULE_CPP

// D_draw_capsule at 0x152740, 2032 bytes.

#include "include/vu0.h"

extern "C" float fabsf(float);
extern "C" float sinf(float);
extern "C" float cosf(float);
extern float DAT_0053e840[];

void D_draw_line_3D(float *p1, float *p2, unsigned int Rgb);

inline float tbl_sin(float r)
{
    union { float f; int i; } t;
    t.f = 12582912.0f + 651.8986206054688f * r;
    return DAT_0053e840[t.i & 0xfff];
}

inline float tbl_cos(float r)
{
    union { float f; int i; } t;
    t.f = 12582912.0f + 651.8986206054688f * r;
    return DAT_0053e840[(t.i + 1024) & 0xfff];
}

void D_draw_capsule(float *p1, float *p2, float radius, unsigned int Rgb)
{
    sceVu0FVECTOR a;
    sceVu0FVECTOR ofs;
    sceVu0FMATRIX m;
    int k;
    float angle;
    float sin_;
    float cos_;
    unsigned int i;

    sceVu0SubVector(a, p2, p1);
    sceVu0Normalize(a, a);
    if (fabsf(a[2]) < fabsf(a[0])) {
        if (fabsf(a[2]) < fabsf(a[1])) {
            sceVu0FVECTOR t = { a[1], a[0], a[2] };
            sceVu0OuterProduct(ofs, a, t);
        } else {
            sceVu0FVECTOR t = { a[2], a[1], a[0] };
            sceVu0OuterProduct(ofs, a, t);
        }
    } else {
        if (fabsf(a[0]) < fabsf(a[1])) {
            sceVu0FVECTOR t = { a[0], a[2], a[1] };
            sceVu0OuterProduct(ofs, a, t);
        } else {
            sceVu0FVECTOR t = { a[2], a[1], a[0] };
            sceVu0OuterProduct(ofs, a, t);
        }
    }
    sceVu0Normalize(ofs, ofs);
    sceVu0FVECTOR ps[8];

    for (k = 0; k < 8; k++) {
        angle = 2.0f * (3.1415927f * ((float)k / 8.0f));
        angle *= 0.5f;
        sin_ = sinf(angle);
        cos_ = cosf(angle);
        {
            sceVu0FVECTOR q = { sin_ * a[0], sin_ * a[1], sin_ * a[2], cos_ };
            m[0][0] = 1.0f - 2.0f * (q[1] * q[1] + q[2] * q[2]);
            m[0][1] = 2.0f * (q[0] * q[1] - q[3] * q[2]);
            m[0][2] = 2.0f * (q[0] * q[2] + q[3] * q[1]);
            m[0][3] = 0.0f;
            m[1][0] = 2.0f * (q[0] * q[1] + q[3] * q[2]);
            m[1][1] = 1.0f - 2.0f * (q[0] * q[0] + q[2] * q[2]);
            m[1][2] = 2.0f * (q[1] * q[2] - q[3] * q[0]);
            m[1][3] = 0.0f;
            m[2][0] = 2.0f * (q[0] * q[2] - q[3] * q[1]);
            m[2][1] = 2.0f * (q[1] * q[2] + q[3] * q[0]);
            m[2][2] = 1.0f - 2.0f * (q[0] * q[0] + q[1] * q[1]);
            m[2][3] = 0.0f;
            m[3][0] = 0.0f;
            m[3][1] = 0.0f;
            m[3][2] = 0.0f;
            m[3][3] = 1.0f;
            sceVu0ApplyMatrix(ps[k], m, ofs);
        }
    }

    sceVu0FVECTOR b;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0SubVector(b, p2, p1);
    for (i = 0; i < 8; i++) {
        sceVu0ScaleVector(v1, ps[i], radius);
        sceVu0ScaleVector(v2, ps[i], radius);
        sceVu0AddVector(v1, v1, p1);
        sceVu0AddVector(v2, v2, p2);
        D_draw_line_3D(v1, v2, Rgb);
        {
            float mm;
            sceVu0FVECTOR t;
            for (mm = 0.0f; mm <= 1.0f; mm += 0.25f) {
                sceVu0ScaleVector(t, b, mm);
                sceVu0AddVector(t, t, p1);
                sceVu0ScaleVector(v1, ps[i], radius);
                sceVu0ScaleVector(v2, ps[(i + 1) & 7], radius);
                sceVu0AddVector(v1, v1, t);
                sceVu0AddVector(v2, v2, t);
                D_draw_line_3D(v1, v2, Rgb);
            }
        }
        {
            float mm;
            sceVu0FVECTOR t1;
            sceVu0FVECTOR t2;
            sceVu0FVECTOR a1;
            sceVu0FVECTOR a2;
            for (mm = 0.0f; mm < 3.1415927f / 2.0f; mm += 0.2f) {
                sceVu0ScaleVector(t1, ps[i], radius * tbl_sin(mm));
                sceVu0ScaleVector(t2, ps[i], radius * tbl_sin(mm + 0.2f));
                sceVu0ScaleVector(a1, a, radius * tbl_cos(mm));
                sceVu0ScaleVector(a2, a, radius * tbl_cos(mm + 0.2f));
                sceVu0SubVector(v1, t1, a1);
                sceVu0SubVector(v2, t2, a2);
                sceVu0AddVector(v1, v1, p1);
                sceVu0AddVector(v2, v2, p1);
                D_draw_line_3D(v1, v2, Rgb);
                sceVu0AddVector(v1, t1, a1);
                sceVu0AddVector(v2, t2, a2);
                sceVu0AddVector(v1, v1, p2);
                sceVu0AddVector(v2, v2, p2);
                D_draw_line_3D(v1, v2, Rgb);
            }
        }
    }
}

#endif
