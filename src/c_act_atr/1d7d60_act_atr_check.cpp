// act_atr_check  0x1d7d60  (112 bytes)  from c_act_atr.cpp
// classACT_ATR::act_atr_check.  Picks the ACT_ATR_PARAM for the button from
// this->m10 (pressed) or this->m4, then validates the id/type bytes and the
// attribute (0xff matches any attribute) before returning it.
//
// The single result variable with `goto done` is the exact shape: it gives
// retail's one shared epilogue at 0x1d7dc8, with the null case branching
// straight to it, the id/type failure zeroing r and branching to it, and the
// attribute failure zeroing r in place.  Early `return 0`s instead tail-merge
// the two zero blocks and land 14 words away; a compound `if` that zeroes r
// on the null test is one word off because it routes r==0 through the failure
// block instead of straight to the epilogue.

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

    ACT_ATR_PARAM *act_atr_check(unsigned char button, unsigned char id,
                                 unsigned char type, unsigned char attr);
};

ACT_ATR_PARAM *classACT_ATR::act_atr_check(unsigned char button,
                                           unsigned char id,
                                           unsigned char type,
                                           unsigned char attr)
{
    ACT_ATR_PARAM *r = button ? m10 : m4;
    if (r == 0)
        goto done;
    if (r->m0 != id || r->m1 != type) {
        r = 0;
        goto done;
    }
    if (attr != 255 && r->m66 != attr)
        r = 0;
done:
    return r;
}
