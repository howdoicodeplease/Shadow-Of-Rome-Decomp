// Recovered from c_character.cpp: weapon_throw_spd_calc2 at 0x1b4f60, 484 bytes.

#ifndef RECOVERED_WEAPON_THROW_SPD_CALC2_CPP
#define RECOVERED_WEAPON_THROW_SPD_CALC2_CPP

// Recovered from c_character.cpp: classCHARACTER::weapon_throw_spd_calc2 at 0x1b4f60, 484 bytes.
// Throw speed for a weapon from pos0 to pos1: clamps the XZ distance to
// [dist_min, dist_max], works out the flight time from the XZ speed and the
// gravity terms (solving the quadratic in double precision when there is a
// real root), stores the distance and time when asked, and returns the Y
// speed needed to reach pos1's height in that time.

#include "include/vu0.h"

extern "C" float sqrtf(float);
extern "C" double sqrt(double);

class classCHARACTER {
public:
    float weapon_throw_spd_calc2(float *pos0, float *pos1, float spd_xz, float grav_y, float grav_z,
                                 float dist_min, float dist_max, float *pDist, int *pTime);
};

float classCHARACTER::weapon_throw_spd_calc2(float *pos0, float *pos1, float spd_xz, float grav_y,
                                             float grav_z, float dist_min, float dist_max,
                                             float *pDist, int *pTime)
{
    float t;
    float dist;
    float dd;

    grav_z *= -1.0f;
    grav_y *= -1.0f;
    dist = sqrtf((pos1[0] - pos0[0]) * (pos1[0] - pos0[0]) + (pos1[2] - pos0[2]) * (pos1[2] - pos0[2]));
    if (dist < dist_min) {
        dist = dist_min;
    } else if (!(dist <= dist_max)) {
        dist = dist_max;
    }
    if (grav_z == 0.0f) {
        t = dist / spd_xz;
    } else {
        dd = spd_xz * spd_xz - 4.0f * (grav_y / 2.0f) * dist;
        if (dd < 0.0f) {
            t = -spd_xz / grav_z;
        } else {
            t = (-spd_xz + sqrt(dd)) / grav_y;
        }
    }
    if (pDist != 0) {
        *pDist = dist;
    }
    if (pTime != 0) {
        *pTime = (int)t;
    }
    return ((pos1[1] - pos0[1]) - t * (grav_y * t) / 2.0f) / t;
}

#endif
