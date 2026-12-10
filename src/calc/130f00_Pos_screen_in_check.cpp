#ifndef RECOVERED_CALC_POS_SCREEN_IN_CHECK_CPP
#define RECOVERED_CALC_POS_SCREEN_IN_CHECK_CPP

// Recovered from calc.cpp: Pos_screen_in_check at 0x130f00, 148 bytes.
// Runs the perspective divide/clip helper into a 4-int vector and a float,
// converts x/y to screen space ((v >> 4) - 1792 / 1936) and reports whether
// the point lies inside the 513x225 screen window.
//
// The bounds must be written as an early-return `||` chain with `> 512` and
// `> 224`: the `<`/`>=` conjunct form makes MWCC invert the last branch and
// move the return-1 block, changing the layout.

int Vu0_rot_trans_pers_NClip(int *v0, float *v1, float *divw);

int Pos_screen_in_check(float *pos)
{
    int ivec[4];
    float q;

    if (Vu0_rot_trans_pers_NClip(ivec, pos, &q) == 0)
        return 0;
    ivec[0] = (ivec[0] >> 4) - 1792;
    ivec[1] = (ivec[1] >> 4) - 1936;
    if (ivec[0] < 0 || ivec[0] > 512
        || ivec[1] < 0 || ivec[1] > 224)
        return 0;
    return 1;
}

#endif
