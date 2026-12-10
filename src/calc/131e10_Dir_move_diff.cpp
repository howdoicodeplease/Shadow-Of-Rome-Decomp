// Recovered from calc.cpp: Dir_move_diff at 0x131e10, 264 bytes.
// group1 clean C

#ifndef RECOVERED_DIR_MOVE_DIFF_CPP
#define RECOVERED_DIR_MOVE_DIFF_CPP

// Recovered from calc.cpp: Dir_move_diff at 0x131e10, 264 bytes.
// Turns *pDir towards tgt_dir by 1/div of the remaining angle (at least
// one unit, at most add_dir); returns 0 once the target is reached.

int Dir_move_diff(short *pDir, short tgt_dir, short add_dir, int div)
{
    int ret = 1;
    int diff;

    if (div == 0) {
        div = 1;
    }
    diff = (tgt_dir & 0xfff) - (*pDir & 0xfff);
    if ((unsigned int)(diff + 0x800) > 0x1000) {
        diff = (-diff ^ 0xfff) + 1;
    }
    if (diff < -div || diff > div) {
        diff = diff / div;
    } else if (diff == 0) {
        ret = 0;
        diff = 0;
    } else if (diff > 0) {
        diff = 1;
    } else {
        diff = -1;
    }
    if (diff >= -add_dir && diff <= add_dir) {
        *pDir += (short)diff;
    } else if (diff > 0) {
        *pDir += add_dir;
    } else {
        *pDir -= add_dir;
    }
    return ret;
}

#endif
