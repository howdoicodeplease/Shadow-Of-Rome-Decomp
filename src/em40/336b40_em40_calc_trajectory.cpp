// Recovered from em40.cpp: em40_calc_trajectory at 0x336b40, 224 bytes.
// group2 park, C with vu0.h helper (autohelp)

#include "include/vu0.h"
// Recovered from em40.cpp: em40_calc_trajectory at 0x336b40, 224 bytes.
// NOT byte-exact yet: 232 vs 224 bytes, 31 words. Distance/clamp block and
// final vy formula match; remaining is the t/xt/spd_z zero-guard branch
// layout and the f0/f1 assignment for t vs zero.

#ifndef RECOVERED_EM40_CALC_TRAJECTORY_CPP
#define RECOVERED_EM40_CALC_TRAJECTORY_CPP

extern "C" float sqrtf(float);

void em40_calc_trajectory(float * spd, float * pos1, float * pos2, int frame,
                          float gy, float range_min, float range_max)
{
    float xt;
    float t;
    float vy;
    float spd_z;
    float dx;
    float dz;

    dz = pos2[2] - pos1[2];
    dx = pos2[0] - pos1[0];
    xt = sqrtf(dz * dz + dx * dx);
    if (xt < range_min) {
        xt = range_min;
    }
    if (!(xt <= range_max)) {
        xt = range_max;
    }
    spd[0] = 0.0f;
    t = xt / Vu0IntToFloat(frame);
    spd[2] = t;
    spd_z = t;
    if (t == 0.0f) {
        goto zero;
    }
    if (xt == 0.0f) {
        goto zero;
    }
    {
        float frame_f = xt / t;
        if (frame_f == 0.0f) {
            goto zero;
        }
        vy = (pos1[1] - pos2[1]) / frame_f + gy * frame_f / 2.0f;
        spd[1] = vy;
        return;
    }
zero:
    spd[1] = spd_z;
}

#endif
