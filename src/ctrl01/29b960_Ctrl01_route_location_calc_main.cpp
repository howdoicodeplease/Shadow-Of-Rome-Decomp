// Recovered from ctrl01.cpp: Ctrl01_route_location_calc_main at 0x29b960, 484 bytes.

#ifndef RECOVERED_CTRL01_ROUTE_LOCATION_CALC_MAIN_CPP
#define RECOVERED_CTRL01_ROUTE_LOCATION_CALC_MAIN_CPP

// Recovered from ctrl01.cpp: Ctrl01_route_location_calc_main at 0x29b960, 484 bytes.
// Decides whether the sub racer is ahead of (1) or behind (-1) the main
// racer on the race route: by node order and lap when they are 3 or more
// nodes apart, otherwise, when they are at least 50 apart, by whether the
// sub racer is in front of the main racer's facing. Returns 0 when it cannot
// tell (off the route, or too close).

#include "include/vu0.h"

struct RACE_ROUTE_NODE {
    short mNo;                      // +0x0
};

class classRACE_ROUTE {
public:
    RACE_ROUTE_NODE *near_dir_vector_get(float *pos, float *dvec, short *pDir, float *ispos);
};

extern classRACE_ROUTE DAT_00545210;
void Vu0_make_matrix_Y(float (*m)[4], short ry);

int Ctrl01_route_location_calc_main(float *main_pos, short main_dir, float *sub_pos, int main_lap, int sub_lap)
{
    RACE_ROUTE_NODE *pMain_node;
    RACE_ROUTE_NODE *pSub_node;
    sceVu0FVECTOR dvec;
    sceVu0FVECTOR dvec2;
    sceVu0FVECTOR ispos0;
    sceVu0FVECTOR ispos1;
    int main_order;
    int sub_order;
    int diff;
    float f0;
    sceVu0FMATRIX m;

    pMain_node = DAT_00545210.near_dir_vector_get(main_pos, dvec, 0, ispos0);
    pSub_node = DAT_00545210.near_dir_vector_get(sub_pos, dvec, 0, ispos1);
    if (pMain_node == 0 || pSub_node == 0) {
        return 0;
    }
    main_order = pMain_node->mNo * (main_lap + 1);
    sub_order = pSub_node->mNo * (sub_lap + 1);
    diff = main_order - sub_order;
    if (diff < 0) diff = -diff;
    if (diff > 2) {
        if (main_order < sub_order) {
            return 1;
        }
        if (sub_order < main_order) {
            return -1;
        }
    }
    if ((ispos1[0] - ispos0[0]) * (ispos1[0] - ispos0[0]) + (ispos1[2] - ispos0[2]) * (ispos1[2] - ispos0[2]) < 2500.0f) {
        return 0;
    }
    dvec[2] = 1.0f;
    dvec[3] = 0.0f;
    dvec[1] = 0.0f;
    dvec[0] = 0.0f;
    Vu0_make_matrix_Y(m, main_dir);
    sceVu0ApplyMatrix(dvec, m, dvec);
    sceVu0SubVector(dvec2, sub_pos, main_pos);
    sceVu0Normalize(dvec2, dvec2);
    f0 = sceVu0InnerProduct(dvec, dvec2);
    if (f0 < 0.0f) {
        return -1;
    }
    {
        unsigned int ret = 1;

        if (f0 <= 0.0f) {
            ret = 0;
        }
        return (unsigned char)ret;
    }
}

#endif
