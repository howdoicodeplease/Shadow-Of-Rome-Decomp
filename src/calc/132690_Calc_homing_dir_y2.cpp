// Recovered from calc.cpp: Calc_homing_dir_y2 at 0x132690, 212 bytes.
// small thread clean C

#ifndef RECOVERED_CALC_HOMING_DIR_Y2_CPP
#define RECOVERED_CALC_HOMING_DIR_Y2_CPP

// Calc_homing_dir_y2  0x132690  (212 bytes)  from calc.cpp
// Signed turn from dir toward the heading (x0,z0)->(x1,z1), limited to add.

extern "C" float FUN_0011f840(float, float);

short Calc_homing_dir_y2(float x0, float z0, float x1, float z1, short dir, short add)
{
    short rot;

    rot = ((short)(int)(FUN_0011f840(x1 - x0, z1 - z0) * 651.8986206054688f) - dir) & 0xfff;
    if (rot < 2048)
        return (rot < add) ? rot : add;
    if (4096 - rot < add)
        return rot - 4096;
    return -add;
}

#endif
