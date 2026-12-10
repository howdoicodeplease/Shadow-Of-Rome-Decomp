// Recovered from c_adj_scr.cpp: line_grid_touch_check at 0x153a30, 744 bytes.
// line_grid_touch_check: copy helpers mixed

// Recovered from c_adj_scr.cpp: line_grid_touch_check at 0x153a30, 744 bytes.
// Checks whether the segment pos0-pos1 touches the grid cell at grid_pos of
// size grid_size, on the X and Z axes. The segment is moved into cell space
// and, per axis, rejected if it lies wholly outside; otherwise any end
// outside the cell is pulled back to the cell edge. It touches if either
// clipped end then lies inside the cell, with 0.01 of slack.

#ifndef RECOVERED_LINE_GRID_TOUCH_CHECK_CPP
#define RECOVERED_LINE_GRID_TOUCH_CHECK_CPP

#include "include/vu0.h"

int line_grid_touch_check(float *pos0, float *pos1, float *grid_pos, float *grid_size)
{
    sceVu0FVECTOR tpos0;
    sceVu0FVECTOR tpos1;
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1;
    float dis;
    int i;

    sceVu0SubVector(tpos0, pos0, grid_pos);
    sceVu0SubVector(tpos1, pos1, grid_pos);
    for (i = 0; i < 3; i += 2) {
        if (tpos0[i] < tpos1[i]) {
            Vu0CopyVector(vec0, tpos0);
            Vu0CopyVectorMove(vec1, tpos1);
        } else {
            Vu0CopyVectorMove(vec0, tpos1);
            Vu0CopyVectorMove(vec1, tpos0);
        }
        if (vec1[i] < 0.0f || !(vec0[i] < grid_size[i])) {
            return 0;
        }
        dis = vec1[i] - vec0[i];
        Vu0CopyVectorMove(tpos0, vec0);
        Vu0CopyVectorMove(tpos1, vec1);
        if (dis <= 0.0f) {
            continue;
        }
        if (vec0[i] < 0.0f) {
            sceVu0InterVector(tpos0, vec1, vec0, -vec0[i] / dis);
        }
        if (!(vec1[i] <= grid_size[i])) {
            sceVu0InterVector(tpos1, vec0, vec1, (vec1[i] - grid_size[i]) / dis);
        }
    }
    if (-0.01f <= tpos0[0] && tpos0[0] <= 0.01f + grid_size[0] &&
        -0.01f <= tpos0[2] && tpos0[2] <= 0.01f + grid_size[2]) {
        return 1;
    }
    if (-0.01f <= tpos1[0] && tpos1[0] <= 0.01f + grid_size[0] &&
        -0.01f <= tpos1[2] && tpos1[2] <= 0.01f + grid_size[2]) {
        return 1;
    }
    return 0;
}

#endif
