// Recovered from c_world_route.cpp: area_rect_suspend_set at 0x297800, 248 bytes.
// area_rect_suspend_set mat overload

#ifndef RECOVERED_AREA_RECT_SUSPEND_SET_CPP
#define RECOVERED_AREA_RECT_SUSPEND_SET_CPP

// classWORLD_ROUTE::area_rect_suspend_set(int, int, float (*)[4], float *, float *) at 0x297800 (c_world_route.cpp).

#include "include/vu0.h"

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int flag, int area_no, float * p0, float * p1);
    int area_rect_suspend_set(int flag, int area_no, sceVu0FVECTOR * mat, float * rad0, float * rad1);
};

int classWORLD_ROUTE::area_rect_suspend_set(int flag, int area_no, sceVu0FVECTOR * mat, float * rad0, float * rad1)
{
    sceVu0FVECTOR p0;
    sceVu0FVECTOR p1;
    float tmp;

    sceVu0ApplyMatrix(p0, mat, rad0);
    sceVu0ApplyMatrix(p1, mat, rad1);
    if (!(p0[0] <= p1[0])) {
        tmp = p0[0];
        p0[0] = p1[0];
        p1[0] = tmp;
    }
    if (!(p0[1] <= p1[1])) {
        tmp = p0[1];
        p0[1] = p1[1];
        p1[1] = tmp;
    }
    if (!(p0[2] <= p1[2])) {
        tmp = p0[2];
        p0[2] = p1[2];
        p1[2] = tmp;
    }
    return area_rect_suspend_set(flag, area_no, p0, p1);
}

#endif
