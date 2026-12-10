// Recovered from calc.cpp: Dir_get_xy at 0x131fa0, 300 bytes.
// pitch and yaw from pos to tgt

// Recovered from calc.cpp: Dir_get_xy at 0x131fa0, 300 bytes.
// Dir_get_xy: the pitch (*pDir_x) and the yaw (*pDir_y, in -2047..2048) of
// the direction from pos to tgt, in 4096-step angle units.

#ifndef RECOVERED_DIR_GET_XY_CPP
#define RECOVERED_DIR_GET_XY_CPP

extern "C" float FUN_0011f840(float, float);
extern "C" float sqrtf(float);

inline short Dir_get(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return (short)((short)(int)(FUN_0011f840(dx, dy) * 651.8986206054688f) & 0xfff);
}

int Dir_get_xy(float * pos, float * tgt, short * pDir_x, short * pDir_y)
{
    float dist;
    int dir;

    dist = sqrtf((tgt[0] - pos[0]) * (tgt[0] - pos[0]) + (tgt[2] - pos[2]) * (tgt[2] - pos[2]));
    *pDir_x = (short)(int)(2048.0f * FUN_0011f840(tgt[1] - pos[1], dist) / 3.1415927f) & 0xfff;
    dir = Dir_get(pos[0], pos[2], tgt[0], tgt[2]) & 0xfff;
    if (dir > 2048) dir -= 4096;
    *pDir_y = dir;
    return 0;
}

#endif
