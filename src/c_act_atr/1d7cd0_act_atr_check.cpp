// act_atr_check  0x1d7cd0  (136 bytes)  from c_act_atr.cpp
// classACT_ATR::act_atr_check (float* position overload).  Runs hit_check on
// the position and then validates the parameter id; when bit 1 of the flag is
// set it also validates the type byte.
//
// As in the 0x1d7d60 overload, the call result must live in a single result
// variable and the failures must funnel through `goto done`.  Initialising r
// from hit_check keeps the id failure as retail's separate zero-and-branch
// block at 0x1d7d14 and lets the flag test jump straight to the epilogue with
// r intact; the type failure then zeroes r in place.  Early returns merge the
// zero blocks and land 20 words away.

class ACT_ATR_PARAM {
public:
    unsigned char m0;
    unsigned char m1;
    char pad66[0x66 - 2];
    unsigned char m66;
};

class classACT_ATR {
public:
    char pad4[4];
    ACT_ATR_PARAM *m4;
    char pad10[0x10 - 8];
    ACT_ATR_PARAM *m10;

    ACT_ATR_PARAM *hit_check(float *pos, short dir_y, unsigned int flag);
    ACT_ATR_PARAM *act_atr_check(float *pos, unsigned char id,
                                 unsigned char type, short dir_y,
                                 unsigned int flag);
};

ACT_ATR_PARAM *classACT_ATR::act_atr_check(float *pos,
                                           unsigned char id,
                                           unsigned char type,
                                           short dir_y,
                                           unsigned int flag)
{
    ACT_ATR_PARAM *r = hit_check(pos, dir_y, flag);
    if (r == 0)
        goto done;
    if (r->m0 != id) {
        r = 0;
        goto done;
    }
    if ((flag & 2) != 0 && r->m1 != type)
        r = 0;
done:
    return r;
}
