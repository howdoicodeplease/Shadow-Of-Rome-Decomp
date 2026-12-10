// Recovered from calc.cpp: Calc_homing_dir_y at 0x132770, 228 bytes.
// Calc_homing_dir_y

#ifndef RECOVERED_CALC_HOMING_DIR_Y_CPP
#define RECOVERED_CALC_HOMING_DIR_Y_CPP

// Calc_homing_dir_y  0x132770  (228 bytes)
// Turn step toward pos1 from pos0: the y angle difference to dir (0..4095
// units) clamped to +-add.

extern "C" float atan2f(float y, float x);

short Calc_homing_dir_y(float *pos0, float *pos1, short dir, short add)
{
    short rot;

    rot = ((short)(atan2f(pos1[0] - pos0[0], pos1[2] - pos0[2]) * 651.8986f) - dir) & 0xfff;
    if (rot < 2048)
        return rot < add ? rot : add;
    if (4096 - rot < add)
        return rot - 4096;
    return -add;
}

#endif
