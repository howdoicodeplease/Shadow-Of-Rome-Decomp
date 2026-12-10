// Recovered from c_race_route.cpp: near_dist_calc at 0x2b10e0, 212 bytes.
// signed XZ distance; sign from the inner product

#ifndef RECOVERED_NEAR_DIST_CALC_CPP
#define RECOVERED_NEAR_DIST_CALC_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

struct RACE_ROUTE_NODE;

void Vu0_make_matrix_Y(sceVu0FMATRIX m, short rot);

class classRACE_ROUTE {
public:
    RACE_ROUTE_NODE * near_dir_vector_get(float * pos, float * dvec, short * pDir, float * ispos);
    float near_dist_calc(float * pos);
};

float classRACE_ROUTE::near_dist_calc(float * pos)
{
    sceVu0FVECTOR dvec;
    sceVu0FVECTOR ispos;
    sceVu0FVECTOR dvec2;
    float dist;
    sceVu0FMATRIX m;

    if (near_dir_vector_get(pos, dvec, 0, ispos) == 0) {
        return 0.0f;
    }
    dist = sqrtf((ispos[0] - pos[0]) * (ispos[0] - pos[0]) + (ispos[2] - pos[2]) * (ispos[2] - pos[2]));
    Vu0_make_matrix_Y(m, 1024);
    sceVu0ApplyMatrix(dvec, m, dvec);
    sceVu0SubVector(dvec2, ispos, pos);
    if (sceVu0InnerProduct(dvec, dvec2) < 0.0f) {
        dist = -dist;
    }
    return dist;
}

#endif
