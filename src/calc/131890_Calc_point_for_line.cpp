#ifndef RECOVERED_CALC_CALC_POINT_FOR_LINE_CPP
#define RECOVERED_CALC_CALC_POINT_FOR_LINE_CPP

// Recovered from calc.cpp: Calc_point_for_line at 0x131890, 148 bytes.
// Projects point onto the line (vert1, vert2) and leaves the result in cpos:
// bvec = vert2 - vert1, normalize, tmp = point - vert1, t = dot(tmp, bvec),
// tmp += bvec * t, cpos = vert1 + tmp.  Returns 1.
//
// The five vector helpers have no DWARF; their observed prototypes are
// listed below.  The 103268 scale-add takes its float in f12.

extern "C" void ext_00103238(float *dst, float *a, float *b);
extern "C" void ext_001030c0(float *dst, float *a);
extern "C" float ext_00103098(float *a, float *b);
extern "C" void ext_00103268(float *a, float *b, float s);
extern "C" void ext_00103220(float *dst, float *a, float *b);

int Calc_point_for_line(float *cpos, float *vert1, float *vert2, float *point)
{
    float bvec[4];
    float tmp[4];
    float t;

    ext_00103238(bvec, vert2, vert1);
    ext_001030c0(bvec, bvec);
    ext_00103238(tmp, point, vert1);
    t = ext_00103098(tmp, bvec);
    ext_00103268(tmp, bvec, t);
    ext_00103220(cpos, tmp, vert1);
    return 1;
}

#endif
