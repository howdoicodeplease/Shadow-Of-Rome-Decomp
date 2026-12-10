// Recovered from calc.cpp: Calc_vector_direction at 0x1323e0, 304 bytes.
// pitch/yaw of a vector packed in one word

// Recovered from calc.cpp: Calc_vector_direction at 0x1323e0, 304 bytes.
// Calc_vector_direction: the pitch (low 16 bits) and yaw (high 16 bits) of
// vector Vec, each in 4096-step angle units.

#ifndef RECOVERED_CALC_VECTOR_DIRECTION_CPP
#define RECOVERED_CALC_VECTOR_DIRECTION_CPP

extern "C" float FUN_0011f840(float, float);
extern "C" float sqrtf(float);

unsigned int Calc_vector_direction(float * Vec)
{
    float dist;
    int dir0;
    int dir1;

    dist = sqrtf(Vec[0] * Vec[0] + Vec[2] * Vec[2]);
    if (Vec[1] < 0.0f) {
        dir0 = (int)(FUN_0011f840(-Vec[1], dist) * 651.8986206054688f);
    } else {
        dir0 = -(int)(FUN_0011f840(Vec[1], dist) * 651.8986206054688f);
    }
    if (Vec[0] < 0.0f) {
        dir1 = 4096 - (int)(FUN_0011f840(-Vec[0], Vec[2]) * 651.8986206054688f);
    } else {
        dir1 = (int)(FUN_0011f840(Vec[0], Vec[2]) * 651.8986206054688f);
    }
    return (dir0 & 0xfff) | ((dir1 & 0xfff) << 16);
}

#endif
